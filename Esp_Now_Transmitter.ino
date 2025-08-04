#include <WiFi.h>
#include <esp_now.h>

// Define Pins
#define JOY_X 34  // Analog Pin for Joystick X-axis
#define JOY_Y 35  // Analog Pin for Joystick Y-axis
#define BUTTON1 32
#define BUTTON2 33

// Define Struct for Sending Data
typedef struct ControllerData {
  int16_t joyX;
  int16_t joyY;
  uint8_t button1;
  uint8_t button2;
} ControllerData;

ControllerData controllerData;

// MAC Address of Receiver (Replace with your Receiver ESP32 MAC)
uint8_t receiverMAC[] = {0x24, 0x6F, 0x28, 0xAB, 0xCD, 0xEF};

// Callback when Data is Sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);

  // Initialize GPIOs
  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);

  // Initialize WiFi in STA Mode
  WiFi.mode(WIFI_STA);
  Serial.println("ESP-NOW Joystick Controller");

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    ESP.restart();
  }

  // Register Send Callback
  esp_now_register_send_cb(OnDataSent);

  // Add Peer (Receiver)
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  // Read Joystick Values
  controllerData.joyX = analogRead(JOY_X);
  controllerData.joyY = analogRead(JOY_Y);

  // Read Buttons (Invert because of INPUT_PULLUP)
  controllerData.button1 = !digitalRead(BUTTON1);
  controllerData.button2 = !digitalRead(BUTTON2);

  // Send Data via ESP-NOW
  esp_err_t result = esp_now_send(receiverMAC, (uint8_t *)&controllerData, sizeof(controllerData));

  if (result != ESP_OK) {
    Serial.println("Error sending data");
  }

  delay(50); // ~20Hz refresh rate
}
