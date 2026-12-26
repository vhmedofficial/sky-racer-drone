#pragma once
#include <cstddef>
#include <WiFi.h>
#include <esp_wifi.h>
#include "WifiEspNow.h"

#define _wifi_set_channel(c) esp_wifi_set_channel(c, WIFI_SECOND_CHAN_NONE)

#include "Protocol.h"

namespace EspNowRcLink {

struct Message
{
  uint8_t mac[WIFIESPNOW_ALEN];
  uint8_t len;
  union {
    uint8_t type;
    uint8_t payload[64]; // Match largest protocol size
  };
};

inline uint8_t checksum(const uint8_t *data, size_t len)
{
  uint8_t csum = 0x55;
  for(size_t i = 0; i < len; i++)
  {
    csum ^= data[i];
  }
  return csum;
}

template<typename M>
uint8_t checksum(const M& m)
{
  const uint8_t *data = reinterpret_cast<const uint8_t*>(&m);
  const size_t len = sizeof(M) - 1;
  return checksum(data, len);
}

}
