#include <WiFi.h>
#include <esp_now.h>

// Define Struct for Receiving Data
typedef struct ControllerData {
  int16_t joyX;
  int16_t joyY;
  uint8_t button1;
  uint8_t button2;
} ControllerData;

ControllerData incomingData;

// Callback when Data is Received
void OnDataRecv(const uint8_t *mac_addr, const uint8_t *incomingDataBytes, int len) {
  memcpy(&incomingData, incomingDataBytes, sizeof(incomingData));
  Serial.print("Joystick X: ");
  Serial.print(incomingData.joyX);
  Serial.print(" | Joystick Y: ");
  Serial.print(incomingData.joyY);
  Serial.print(" | Button1: ");
  Serial.print(incomingData.button1);
  Serial.print(" | Button2: ");
  Serial.println(incomingData.button2);
}

void setup() {
  Serial.begin(115200);

  // Set WiFi to Station Mode
  WiFi.mode(WIFI_STA);
  Serial.println("ESP-NOW Receiver Started");

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    ESP.restart();
  }

  // Register Receive Callback
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
  // Nothing here; data comes via callback
}
