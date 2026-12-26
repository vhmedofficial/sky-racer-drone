#include "Transmitter.h"
#include <esp_now.h>
#include <algorithm>
#include <vector>

namespace EspNowRcLink {

const uint8_t Transmitter::BCAST_PEER[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

template<typename M>
void _send(const uint8_t* mac, M& m)
{
  m.csum = checksum(m);
  WifiEspNow.send(mac, (const uint8_t*)&m, sizeof(M));
}

void Transmitter::_handleRx(const uint8_t *mac, const uint8_t *buf, int count, void *arg)
{
  auto dev = reinterpret_cast<Transmitter*>(arg);
  if(!dev) return;

  if(count < 2 || count > 64) return; // Re-verified: count must be within Message payload limits
  if(checksum(buf, count - 1) != buf[count - 1]) return;

  if(dev->_state == TRANSMITTING && !dev->_allowed(mac)) return;

  Message m;
  memcpy(m.mac, mac, 6);
  m.len = count; // No need for std::min here as count is already capped at 64
  memcpy(m.payload, buf, count);
  dev->_queue.push(m);
}

Transmitter::Transmitter() {}

int Transmitter::begin(uint32_t bindKey, bool enSoftAp)
{
  _bind_key = bindKey;
  _softap = enSoftAp;
  WiFi.mode(WIFI_AP_STA); // Use AP_STA mode to ensure both interfaces are available
  
  if (_softap)
  {
    if(!WiFi.softAP("ESPNOW-TX", nullptr, _channel, 0)) return 0;
  }

  if (!WifiEspNow.begin()) return 0;
  WifiEspNow.onReceive(_handleRx, this);

  return 1;
}

void Transmitter::end()
{
  WifiEspNow.end();
  if (_softap)
  {
    WiFi.softAPdisconnect(true);
    _softap = false;
  }
}

int Transmitter::update()
{
  switch(_state)
  {
    case DISCOVERING:
      _handleDiscovery();
      break;
    case TRANSMITTING:
      _handleTransmit();
      break;
  }
  _handleReceived();
  return 0;
}

void Transmitter::_handleDiscovery()
{
  uint32_t now = millis();
  if(now >= _next_discovery)
  {
    _channel++;
    if(_channel > 13) _channel = 1;
    _wifi_set_channel(_channel);
    _next_discovery = now + 200;
  }
}

void Transmitter::_handleTransmit()
{
  if(_ready)
  {
    _send(_peer, _channels);
    _ready = false;
  }
}

void Transmitter::_handleReceived()
{
  while (!_queue.empty())
  {
    const Message& m = _queue.front();

    if (m.type == PAIR_REQ)
    {
      const auto pr = reinterpret_cast<const MessagePairRequest*>(m.payload);
      if(pr->bindKey == _bind_key && pr->channel >= WIFI_CHANNEL_MIN && pr->channel <= WIFI_CHANNEL_MAX)
      {
        _channel = pr->channel;
        int cErr = _wifi_set_channel(_channel);
        
        uint8_t myMac[6];
        WiFi.macAddress(myMac);
        
        _state = TRANSMITTING;
        memcpy(_peer, m.mac, 6);
        
        esp_now_peer_info_t pi{};
        memset(&pi, 0, sizeof(pi));
        memcpy(pi.peer_addr, _peer, 6);
        pi.channel = _channel;
        pi.encrypt = false;
        pi.ifidx = WIFI_IF_STA;

        if (esp_now_is_peer_exist(_peer)) {
            esp_now_mod_peer(&pi);
        } else {
            esp_now_add_peer(&pi);
        }
        
        MessagePairResponse res;
        res.csum = checksum(res);
        esp_now_send(_peer, (const uint8_t*)&res, sizeof(res));
      }
    }
    else if (m.type == FC_DATA)
    {
      memcpy(&_sensors, m.payload, sizeof(MessageFc));
    }
    
    _queue.pop();
  }
}

void Transmitter::setChannel(size_t c, unsigned int value)
{
  value = constrain(value, (unsigned int)880, (unsigned int)2120);
  switch(c)
  {
    case 0: _channels.ch1 = value; break;
    case 1: _channels.ch2 = value; break;
    case 2: _channels.ch3 = value; break;
    case 3: _channels.ch4 = value; break;
    case 4: _channels.ch5 = MessageRc::encodeAux(value); break;
    case 5: _channels.ch6 = MessageRc::encodeAux(value); break;
    case 6: _channels.ch7 = MessageRc::encodeAux(value); break;
    case 7: _channels.ch8 = MessageRc::encodeAux(value); break;
  }
}

bool Transmitter::_allowed(const uint8_t *mac) const
{
  return memcmp(_peer, mac, 6) == 0;
}

int Transmitter::getSensor(size_t id) const
{
  switch(id)
  {
    case 0: return _sensors.ch1;
    case 1: return _sensors.ch2;
    case 2: return _sensors.ch3;
    case 3: return _sensors.ch4;
  }
  return -1;
}

void Transmitter::commit()
{
  _ready = true;
}

}
