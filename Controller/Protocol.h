#pragma once
#include <Arduino.h>

namespace EspNowRcLink {

enum MessageType: uint8_t {
  RC_DATA  = 0x01,
  FC_ALIVE = 0x10,
  FC_DATA  = 0x11,
  PAIR_REQ = 0xfe,
  PAIR_RES = 0xff,
};

static const size_t WIFI_CHANNEL_MIN = 1;
static const size_t WIFI_CHANNEL_MAX = 13;
static const size_t WIFI_CHANNEL_DEFAULT = 7;

static const size_t RC_CHANNEL_MIN = 0;
static const size_t RC_CHANNEL_MAX = 7;

static const size_t PWM_INPUT_MIN = 880;
static const size_t PWM_INPUT_CENTER = 1500;
static const size_t PWM_INPUT_MAX = 2120;

static const size_t LINK_DISCOVERY_INTERVAL_MS = 200;

struct MessageRc
{
  MessageType type = RC_DATA;
  int16_t ch1 = 1500;
  int16_t ch2 = 1500;
  int16_t ch3 = 1000;
  int16_t ch4 = 1500;
  int8_t ch5 = 0;
  int8_t ch6 = 0;
  int8_t ch7 = 0;
  int8_t ch8 = 0;
  uint8_t csum;
  static int8_t encodeAux(int x)
  {
    x = constrain(x, (int)PWM_INPUT_MIN, (int)PWM_INPUT_MAX) - PWM_INPUT_CENTER;
    int round = x > 0 ? 2 : -2;
    return (int8_t)((x + round) / 5);
  }
} __attribute__((packed));

struct MessageFc
{
  MessageType type = FC_DATA;
  int16_t ch1 = 0;
  int16_t ch2 = 0;
  int8_t ch3 = 0;
  int8_t ch4 = 0;
  uint8_t csum;
} __attribute__((packed));

struct MessagePairRequest
{
  MessageType type = PAIR_REQ;
  uint8_t channel = WIFI_CHANNEL_DEFAULT;
  uint32_t bindKey = 0;
  uint8_t csum;
} __attribute__((packed));

struct MessagePairResponse
{
  MessageType type = PAIR_RES;
  uint8_t csum;
} __attribute__((packed));

// FNV-1a hash: convert a Craft Name string to a 32-bit bind key
inline uint32_t calculateBindKey(const char* name) {
  uint32_t h = 2166136261u;
  while (*name) {
    h ^= (uint8_t)*name++;
    h *= 16777619u;
  }
  return h;
}

}
