// Kullanılacak kütüphaneleri ekleme
#include <WiFi.h>
#include <esp_now.h>
#include "secrets.h"

// Pin tanımlamaları
#define BUTTON_I_PIN 12
#define BUTTON_D_PIN 13
#define BUTTON_G_PIN 14
#define BUTTON_A_PIN 27
#define BUTTON_M_PIN 26

// Butonları giriş olarak tanımlama
void setupButtons() {
  pinMode(BUTTON_I_PIN, INPUT_PULLUP);
  pinMode(BUTTON_D_PIN, INPUT_PULLUP);
  pinMode(BUTTON_G_PIN, INPUT_PULLUP);
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_M_PIN, INPUT_PULLUP);
}

void setup() {
  Serial.begin(115200);

  // Buton yapılandırma
  setupButtons();

  // WiFi ve ESP-NOW başlatma
  initWiFiAndEspNow();

  // Gönderim ve callback fonksiyonu
  esp_now_register_send_cb(onDataSent);

  // Peer ekleme işlemi
  addPeer();
}

uint8_t broadcastAddress[] = ROBOT_MAC_ADDRESS;

void addPeer() {
  esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo));  // Yapıyı sıfırlayın
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = WiFi.channel(); 
  peerInfo.encrypt = false;

  if(esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Peer ekleme başarısız");
    return;
  }

  Serial.println("Peer başarıyla eklendi");
}


// WiFi ve ESP-NOW Başlatma 
void initWiFiAndEspNow() {
  // WiFi yi istasyon modunda başlatma
  WiFi.mode(WIFI_STA);

  //ESP-NOW Başlatma kontrolü
  if(esp_now_init() != ESP_OK){
    Serial.println("ESP-NOW Başaltma başarısız");
    return;
  }

  Serial.println("ESP-NOW Başlatıldı");
}

// Callback fonksiyonu
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.print("Mesaj gönderildi: ");
    if (status == 0) {
        Serial.println("BAŞARILI");
    } else {
        Serial.println("BAŞARISIZ");
    }
}

// Buton okuma ve gönderim fonksiyonları
void checkButtonsAndSend() {
  if(digitalRead(BUTTON_I_PIN) == LOW) {
    Serial.println("Robot ileri hareket ediyor");
    sendCommand('I');
    delay(500);
  }

  if(digitalRead(BUTTON_G_PIN) == LOW) {
    Serial.println("Robot geri hareket ediyor");
    sendCommand('G');
    delay(500);
  }

  if(digitalRead(BUTTON_D_PIN) == LOW) {
    Serial.println("Robot duruyor");
    sendCommand('D');
    delay(500);
  }

  if(digitalRead(BUTTON_A_PIN) == LOW) {
    Serial.println("Robot otomatik modda");
    sendCommand('A');
    delay(500);
  }

  if(digitalRead(BUTTON_M_PIN) == LOW) {
    Serial.println("Motor manuel modda");
    sendCommand('M');
    delay(500);
  }
}

void sendCommand(char command) {
  // Gönderilecek komutun veri yapısını hazırlama
  uint8_t data[] = { (uint8_t)command };

  // Gönderim yaptırmak

  esp_err_t result = esp_now_send(broadcastAddress, data, sizeof(data));
  if (result == ESP_OK){
    Serial.print("Komut gönderildi");
    Serial.println(command);
  } else {
    Serial.print("Komut gönderim hatası: ");
    Serial.println(result);
  }
}

void loop() {
  // Buton okuma ve durum kontrolünü sürekli gerçekleştir
  checkButtonsAndSend();
}

