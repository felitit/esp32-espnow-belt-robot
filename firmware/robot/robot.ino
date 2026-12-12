// Kütüphane ekleme
#include <WiFi.h>
#include <esp_now.h>

// Pin tanımlamaları

// BTS7960 
const int RPWM = 25;  // PWM çıkışı - ileri
const int LPWM = 26;  // PWM çıkışı - geri
const int R_EN = 27;  // Sağ motor sürücü etkinleştirme
const int L_EN = 14;  // Sol motor sürücü etkinleştirme

// HC-SR501
#define PIR_SENSOR_1 2 //Ön
#define PIR_SENSOR_2 4 //Arka

// Mod geçişi
bool manual_mode = false; // Manuel mod durumu
bool auto_mode = false; // Otomatik mod durumu
bool previous_manual_mode = false;  // Önceki manuel mod durumu
bool previous_auto_mode = false;    // Önceki otomatik mod durumu


// Komut tanımlama
char input; // Mod geçişi için
char komut; // Hareket komutları için

int(HIZ) = 250;

void setup() {
  // Motor kontrol pinlerini çıkış olarak ayarla
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);

  // Sürücüleri aktif et
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  // Seri haberleşmeyi başlat
  Serial.begin(115200);

  // Wi-Fi modunu başlatma
  WiFi.mode(WIFI_STA); // Wi-Fi yi alıcı modda çalıştırır
  
  // ESP-NOW protokolünü başlatma
  if (esp_now_init() != ESP_OK){
    Serial.println("ESP-NOW Başlatılamadı.");
    return;
  }

  Serial.println("ESP-NOW Başlatıldı.");

  // Callback fonksiyonunu kaydetme
  esp_now_register_recv_cb(onDataRecv);

  Serial.println("Alıcı cihaz çalışıyor.");

}

// Callbach fonksiyonu
void onDataRecv(const esp_now_recv_info* recv_info, const uint8_t* incomingData, int len) {
  Serial.println("Veri alındı: ");
  String receivedData = "";
  for(int i = 0; i<len; i++) {
    receivedData += (char)incomingData[i];
  }

  Serial.println(receivedData);

  // Gelen veriye göre robotu kontrol et
  if (receivedData == "I") {
    motorIleri();
    Serial.println("Robot ileri hareket ediyor");
  }
  else if (receivedData == "G"){
    motorGeri();
    Serial.println("Robot geri hareket ediyor");
  }
  else if (receivedData == "D"){
    motorDur();
    Serial.println("Robot duruyor");
  }
  else if (receivedData == "A"){
    manual_mode = false;
    auto_mode = true;

     if(!previous_auto_mode) {
      Serial.println("Robot otomatik modda");
      previous_auto_mode = true;
      previous_manual_mode = false;
    }
  }
  else if (receivedData == "M") {
    auto_mode = false;
    manual_mode = true;
     if(!previous_manual_mode){
      Serial.println("Robot manuel modda");
      previous_auto_mode = false;
      previous_manual_mode = true;
     }
  }
}

void modSecim() {
  // Seri monitörden komutları oku
  if (Serial.available() > 0) {
    char input = Serial.read(); // Mod geçişi için

    if(input == 'A'){ // Otomatik Moda Geçiş
    manual_mode = false;
    auto_mode = true;
    
     if(!previous_auto_mode) {
      Serial.println("Robot otomatik modda");
      previous_auto_mode = true;
      previous_manual_mode = false;
     }
    }
    else if(input == 'M'){ // Manuel Moda Geçiş
    auto_mode = false;
    manual_mode = true;
     
     if(!previous_manual_mode){
      Serial.println("Robot manuel modda");
      previous_auto_mode = false;
      previous_manual_mode = true;
     }
    }
  }
}

void manuelModKontrol(){
  if(Serial.available() > 0){
    char komut = Serial.read(); //Manuel mod Robot kontrolü

     if (komut == 'I'){
      motorIleri(); // I gelirse robot ileri gider 
      Serial.println("Robot ileri gidiyor");
     } 
     else if (komut == 'G'){
      motorGeri(); // G gelirse robot geri gider
      Serial.println("Robot geri gidiyor");
     }   
     else if (komut == 'D'){
      motorDur(); // D gelirse robot durur
     Serial.println("Robot duruyor");
     }
  }   
}

void otomatikModHareket(){
  int onSensor = digitalRead(PIR_SENSOR_1);
  int arkaSensor = digitalRead(PIR_SENSOR_2);

  if(onSensor == HIGH && arkaSensor == LOW){
    motorGeri(); // Ön sensör algılarsa robot geri gitmesi için
    Serial.println("Ön sensör algıladı motor geriye hareket ediyor");
  }
  else if(onSensor == LOW && arkaSensor == HIGH){
    motorIleri(); // Arka sensör algılarsa robot ileri gitmesi için
    Serial.println("Arka sensör algıladı robot ileri hareket ediyor.");
  }
  else if(onSensor == HIGH && arkaSensor == HIGH){
    motorDur(); // İki sensör de algılarsa robot ileri gitmesi için
    Serial.println("İki sensör de algıladı robot duruyor.");
  }
  else {
    motorIleri(); // İki sensör de algılamazsa motor ileri gitmesi için
  }
}

void loop(){
  modSecim(); // Robotun hangi modda olduğunu kontrol eder
  
  if ( manual_mode){
    manuelModKontrol(); // Manuel mod robot kontrol fonksiyonu
  }
  else if (auto_mode) {
    otomatikModHareket(); // Otomatik mod hareket fonksiyonu
  }

}

void motorIleri() {
  // Motoru ileri hareket ettir
  analogWrite(RPWM, HIZ);  // ileri yön PWM sinyali
  analogWrite(LPWM, 0);
}

void motorGeri() {
  // Motoru geri hareket ettir
  analogWrite(RPWM, 0);
  analogWrite(LPWM, HIZ);  // geri yön PWM sinyali
}

void motorDur() {
  // Motoru durdur
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
}
