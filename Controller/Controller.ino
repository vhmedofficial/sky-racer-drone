#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include "Common.h"
#include "Transmitter.h"

// Initialize the ESP-NOW Transmitter
EspNowRcLink::Transmitter tx;

// ==========================================================
// 🔌 ESP32-C3 SAFE PINS (ADC1 ONLY for Joysticks)
// ==========================================================
const int PIN_ROLL = 0;      // ADC1_CH0
const int PIN_PITCH = 1;     // ADC1_CH1
const int PIN_YAW = 3;       // ADC1_CH3
const int PIN_THROTTLE = 2;  // ADC1_CH4
const int PIN_ARM_BTN = 6;  

// ==========================================================
// 🎯 YOUR NEW C3 CALIBRATED RESTING VALUES
// ==========================================================
const int REST_ROLL = 2218;     
const int REST_PITCH = 2316;    
const int REST_YAW = 2170;      
const int REST_THROTTLE = 1350; 

const int BF_MIN = 1000, BF_MID = 1500, BF_MAX = 2000;

// ==========================================================
// 🛡️ DEADBAND & SPEED
// ==========================================================
const int DEADBAND = 50; 
const float SPEED_FACTOR = 1.0; 

int armStatus = 1000;
bool lastBtn = HIGH; 

// Core mapping function with the built-in dead zone filter
int mapWithCenter(int val, int inMin, int inMid, int inMax, int outMin, int outMid, int outMax) {
  int m = (val <= inMid) ?
    map(val, inMin, inMid, outMin, outMid) :
    map(val, inMid, inMax, outMid, outMax);
    
  return (abs(m - outMid) < DEADBAND) ? outMid : m;
}

void setup() {
  Serial.begin(115200);
  
  // ESP32-C3 ADC resolution is 12-bit by default
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  
  pinMode(PIN_ARM_BTN, INPUT_PULLUP);
  
  // Connect using your specific drone password
  uint32_t bindKey = EspNowRcLink::calculateBindKey("montaser");
  if (!tx.begin(bindKey)) {
    Serial.println("TX Init Failed!");
    while (1) {
      delay(500); // Halt if initialization fails
    }
  }
}

void loop() {
  tx.update();
  
  // 1. Read Raw Analog Voltages
  int rR = analogRead(PIN_ROLL);
  int rP = analogRead(PIN_PITCH);
  int rY = analogRead(PIN_YAW); 
  int rT = 4095 - analogRead(PIN_THROTTLE); // Invert Throttle Hardware
  
  // 2. Map values and apply the deadband
  int raw_bR = constrain(mapWithCenter(rR, 0, REST_ROLL, 4095, BF_MIN, BF_MID, BF_MAX), BF_MIN, BF_MAX);
  int raw_bP = constrain(mapWithCenter(rP, 0, REST_PITCH, 4095, BF_MIN, BF_MID, BF_MAX), BF_MIN, BF_MAX);
  int raw_bY = constrain(mapWithCenter(rY, 0, REST_YAW, 4095, BF_MIN, BF_MID, BF_MAX), BF_MIN, BF_MAX); 
  
  // 3. Apply Speed Factor
  int bR = 1500 + (int)((raw_bR - 1500) * SPEED_FACTOR);
  int bP = 1500 + (int)((raw_bP - 1500) * SPEED_FACTOR);
  int bY = 1500 + (int)((raw_bY - 1500) * SPEED_FACTOR); 

  // Throttle remains untouched
  int bT = constrain(map(rT, REST_THROTTLE, 3900, BF_MIN, BF_MAX), BF_MIN, BF_MAX);

  // 4. Push-Button Toggle Logic
  bool btn = digitalRead(PIN_ARM_BTN);
  if (btn == LOW && lastBtn == HIGH) { 
    armStatus = (armStatus == 1000) ? 1500 : 1000;
    delay(50); 
  }
  lastBtn = btn;
  
  // 5. Transmit
  tx.setChannel(0, bR);       
  tx.setChannel(1, bP);       
  tx.setChannel(2, bT);       
  tx.setChannel(3, bY);       
  tx.setChannel(4, armStatus); 
  tx.commit();                
  
  delay(20);
}