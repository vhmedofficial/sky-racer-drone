#pragma once
#include <queue>
#include "Common.h"
#include "Protocol.h"

namespace EspNowRcLink {

class Transmitter {
public:
  enum State {
    DISCOVERING,
    TRANSMITTING,
  };

  Transmitter();
  bool isTransmitting() const { return _state == TRANSMITTING; }
  int begin(uint32_t bindKey = 0, bool enSoftAp = false);
  void end();
  int update();
  void setChannel(size_t c, unsigned int value);
  int getSensor(size_t sensorId) const;
  void commit();

private:
  void _handleDiscovery();
  void _handleTransmit();
  void _handleReceived();
  bool _allowed(const uint8_t *mac) const;

  static void _handleRx(const uint8_t* mac, const uint8_t *buf, int count, void *arg);
  static const uint8_t BCAST_PEER[6];

  MessageRc _channels;
  MessageFc _sensors;
  size_t _channel = WIFI_CHANNEL_DEFAULT;
  uint8_t _peer[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
  uint32_t _next_discovery = 0;
  State _state = DISCOVERING;
  std::queue<Message> _queue;
  uint32_t _bind_key = 0;
  bool _ready = false;
  bool _softap = false;
};

}
