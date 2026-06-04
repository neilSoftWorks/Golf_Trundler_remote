#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "input.h"
#include "communication.h"

// --- Hardcoded Pairing ---
// TARGET: NEW CART MAC
uint8_t cartAddress[] = {0xE8, 0x3D, 0xC1, 0x8C, 0x0A, 0x80}; 

void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  if (status != ESP_NOW_SEND_SUCCESS) {
      Serial.println("Delivery Fail! (Is Cart ON?)");
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000); 
  Serial.println("\n\n=== GOLF REMOTE C3 BOOTING ===");
  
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
}
