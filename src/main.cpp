#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "input.h"
#include "communication.h"

// --- Hardcoded Pairing ---
uint8_t cartAddress[] = {0xE8, 0x3D, 0xC1, 0x8C, 0x0A, 0x80}; // TARGET: CART

void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  if (status != ESP_NOW_SEND_SUCCESS) {
      Serial.println("Delivery Fail! (Is Cart ON?)");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("REMOTE STARTING (MAC: " + WiFi.macAddress() + ")");
  
  initInput();

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false); 
  
  // Force Channel 1
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  esp_wifi_set_promiscuous(false);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(onDataSent);

  // Register the Cart as a peer
  esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, cartAddress, 6);
  peerInfo.channel = 1; // Explicit channel 1
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer (Cart)");
    return;
  }

  Serial.println("Linked to Cart Successfully.");
}

unsigned long lastSend = 0;

void loop() {
  // Send button states every 50ms (20Hz)
  if (millis() - lastSend > 50) {
    lastSend = millis();
    InputState currentInputs = readInput();
    
    // Local Diagnostic: Print when a button is held
    if (currentInputs.fwd)   Serial.println("LOCAL: [FWD]");
    if (currentInputs.rev)   Serial.println("LOCAL: [REV]");
    if (currentInputs.left)  Serial.println("LOCAL: [LEFT]");
    if (currentInputs.right) Serial.println("LOCAL: [RIGHT]");
    if (currentInputs.stop)  Serial.println("LOCAL: [STOP]");

    // Send state specifically to the Cart
    esp_now_send(cartAddress, (uint8_t *) &currentInputs, sizeof(currentInputs));
  }
}
