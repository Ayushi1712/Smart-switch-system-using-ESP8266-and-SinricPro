#define ENABLE_DEBUG

#ifdef ENABLE_DEBUG
  #define DEBUG_ESP_PORT Serial
  #define NODEBUG_WEBSOCKETS
  #define NDEBUG
#endif

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "SinricPro.h"
#include "SinricProSwitch.h"
#include <map>

// ---------- WiFi & Sinric Credentials ----------
#define WIFI_SSID     "RK PG_204"
#define WIFI_PASS     "8208047642"

#define APP_KEY       "48b365f2-334a-4de7-a5b9-d2d7a0646b62"
#define APP_SECRET    "e2124393-9601-44bc-9f87-f06520c44557-7ac60989-965e-4c5f-b41f-3db0ebbf4136"

// ---------- Device IDs ----------
#define DEVICE_ID_1 "67f77625947cbabd20f5a63c"
#define DEVICE_ID_2 "67f773f0dc4a25d5c3a863a9"

// ---------- Pins ----------
#define RelayPin1    5   // D1 = GPIO5
#define RelayPin2    4   // D2 = GPIO4
#define SwitchPin1   12  // D6
#define SwitchPin2   13  // D7
#define wifiLed      16  // D0

#define TACTILE_BUTTON 1
#define BAUD_RATE 9600
#define DEBOUNCE_TIME 250

// ---------- Structs ----------
typedef struct {
  int relayPIN;
  int flipSwitchPIN;
} deviceConfig_t;

std::map<String, deviceConfig_t> devices = {
  { DEVICE_ID_1, { RelayPin1, SwitchPin1 } },
  { DEVICE_ID_2, { RelayPin2, SwitchPin2 } }
};

typedef struct {
  String deviceId;
  bool lastFlipSwitchState;
  unsigned long lastFlipSwitchChange;
} flipSwitchConfig_t;

std::map<int, flipSwitchConfig_t> flipSwitches;

// ---------- Functions ----------
void setupRelays() {
  for (auto &device : devices) {
    int relayPIN = device.second.relayPIN;
    pinMode(relayPIN, OUTPUT);
    digitalWrite(relayPIN, HIGH); // Relays OFF initially (active LOW)
  }
}

void setupFlipSwitches() {
  for (auto &device : devices) {
    flipSwitchConfig_t flipSwitchConfig;
    int flipSwitchPIN = device.second.flipSwitchPIN;

    pinMode(flipSwitchPIN, INPUT_PULLUP);

    flipSwitchConfig.deviceId = device.first;
    flipSwitchConfig.lastFlipSwitchChange = 0;
    flipSwitchConfig.lastFlipSwitchState = digitalRead(flipSwitchPIN);

    flipSwitches[flipSwitchPIN] = flipSwitchConfig;
  }
}

bool onPowerState(String deviceId, bool &state) {
  Serial.printf("[SinricPro] %s: %s\r\n", deviceId.c_str(), state ? "on" : "off");

  int relayPIN = devices[deviceId].relayPIN;
  digitalWrite(relayPIN, !state); // Active LOW relay

  return true;
}

void handleFlipSwitches() {
  unsigned long actualMillis = millis();

  for (auto &flipSwitch : flipSwitches) {
    unsigned long lastFlipSwitchChange = flipSwitch.second.lastFlipSwitchChange;

    if (actualMillis - lastFlipSwitchChange > DEBOUNCE_TIME) {
      int flipSwitchPIN = flipSwitch.first;
      bool lastFlipSwitchState = flipSwitch.second.lastFlipSwitchState;
      bool flipSwitchState = digitalRead(flipSwitchPIN);

      if (flipSwitchState != lastFlipSwitchState) {
#ifdef TACTILE_BUTTON
        if (!flipSwitchState) { // LOW = button pressed
#endif
          flipSwitch.second.lastFlipSwitchChange = actualMillis;

          String deviceId = flipSwitch.second.deviceId;
          int relayPIN = devices[deviceId].relayPIN;
          bool newRelayState = !digitalRead(relayPIN); // toggle

          digitalWrite(relayPIN, newRelayState);

          SinricProSwitch &mySwitch = SinricPro[deviceId];
          mySwitch.sendPowerStateEvent(!newRelayState); // sync with cloud

          Serial.printf("[Button] Toggled device %s to %s\r\n", deviceId.c_str(), newRelayState ? "OFF" : "ON");
#ifdef TACTILE_BUTTON
        }
#endif
        flipSwitch.second.lastFlipSwitchState = flipSwitchState;
      }
    }
  }
}

void setupWiFi() {
  Serial.printf("\r\n[WiFi] Connecting to %s", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(250);
  }

  digitalWrite(wifiLed, LOW); // LED ON when connected
  Serial.printf("\r\n[WiFi] Connected! IP Address: %s\r\n", WiFi.localIP().toString().c_str());
}

void setupSinricPro() {
  for (auto &device : devices) {
    const char *deviceId = device.first.c_str();
    SinricProSwitch &mySwitch = SinricPro[deviceId];
    mySwitch.onPowerState(onPowerState);
  }

  SinricPro.begin(APP_KEY, APP_SECRET);
  SinricPro.restoreDeviceStates(true);
}

// ---------- Arduino Setup & Loop ----------
void setup() {
  Serial.begin(BAUD_RATE);
  delay(500);

  pinMode(wifiLed, OUTPUT);
  digitalWrite(wifiLed, HIGH); // LED OFF initially

  setupRelays();
  setupFlipSwitches();
  setupWiFi();
  setupSinricPro();
}

void loop() {
  SinricPro.handle();
  handleFlipSwitches();
}
