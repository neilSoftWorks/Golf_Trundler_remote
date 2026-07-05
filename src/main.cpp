#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "input.h"
#include "communication.h"

// --- Configuration ---
#define STATUS_LED 3 // External LED Pin (GPIO 3)

// --- Hardcoded Pairing ---
// TARGET: NEW CART MAC
uint8_t cartAddress[] = {0xE8, 0x3D, 0xC1, 0x8C, 0x0A, 0x80}; 

CartData cartFeedback;
unsigned long lastFeedbackTime = 0;

void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  if (status != ESP_NOW_SEND_SUCCESS) {
      Serial.println("Delivery Fail! (Is Cart ON?)");
  }
}

void onDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  if (len == sizeof(CartData)) {
      memcpy(&cartFeedback, incomingData, sizeof(CartData));
      lastFeedbackTime = millis();
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000); 
  Serial.println("\n\n=== GOLF REMOTE C3 BOOTING ===");
  
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW);
  
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(); 
  WiFi.setSleep(false); 
  
  // Mandatory: Force Channel 1
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous(false);

  Serial.print("Remote MAC: "); Serial.println(WiFi.macAddress());
  Serial.printf("Target Cart MAC: %02X:%02X:%02X:%02X:%02X:%02X\n", 
      cartAddress[0], cartAddress[1], cartAddress[2], cartAddress[3], cartAddress[4], cartAddress[5]);

  initInput();

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(onDataSent);
  esp_now_register_recv_cb(onDataRecv);

  // Register the Cart as a peer
  esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, cartAddress, 6);
  peerInfo.channel = 1; 
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer (Cart)");
    return;
  }

  Serial.println("System Ready.");
}

unsigned long lastSend = 0;

void loop() {
  // --- 1. Send Commands ---
  if (millis() - lastSend > 50) {
    lastSend = millis();
    InputState currentInputs = readInput();
    
    // Remote Debug: Print when button is held
    if (currentInputs.fwd)   Serial.println("CMD: [FWD]");
    if (currentInputs.rev)   Serial.println("CMD: [REV]");
    if (currentInputs.left)  Serial.println("CMD: [LEFT]");
    if (currentInputs.right) Serial.println("CMD: [RIGHT]");
    if (currentInputs.stop)  Serial.println("CMD: [STOP]");

    esp_now_send(cartAddress, (uint8_t *) &currentInputs, sizeof(currentInputs));
  }

  // --- 2. Update Status LED ---
  bool isConnected = (millis() - lastFeedbackTime < 1500);
  
  if (!isConnected) {
      // Fast Blink (Disconnected / Cart Off) -> 5Hz (100ms interval)
      digitalWrite(STATUS_LED, (millis() % 200) < 100);
  } else if (cartFeedback.isManual) {
      // Solid ON (Active / Driving)
      digitalWrite(STATUS_LED, HIGH);
  } else {
      // Slow Blink (Connected but Stopped / Standby) -> 1Hz (500ms interval)
      digitalWrite(STATUS_LED, (millis() % 1000) < 500);
  }
}