#include <WiFi.h>
#include <HTTPClient.h>
#include <EEPROM.h>

const char* ssid = "NAMA_WIFI_ASLI_ANDA";
const char* password = "PASSWORD_WIFI_ASLI_ANDA";

const String serverUrl = "http://192.168.1.46/datalogger/api/create.php";

const byte pinLed = 22;
const byte pinButton = 16;
const byte pinLdr = 34;

const unsigned long intervalKirim = 5000;
const unsigned long intervalRestart = 900000;
unsigned long previousMillisKirim = 0;
unsigned long previousMillisDisplay = 0;
byte ledStatus = 0;

void setup() {
  EEPROM.begin(512);
  ledStatus = EEPROM.read(0);
  pinMode(pinLed, OUTPUT);
  digitalWrite(pinLed, ledStatus);
  pinMode(pinButton, INPUT);
  Serial.begin(115200);
  connectToWiFi();
  Serial.print("Status LED dari EEPROM: ");
  Serial.println(ledStatus);
}

void loop() {
  displayTimer();
  handleLdrReading();
  handleButtonPress();
  handleRestart();
}

void handleButtonPress() {
  if (digitalRead(pinButton) == HIGH) {
    ledStatus = !ledStatus;
    digitalWrite(pinLed, ledStatus);
    EEPROM.write(0, ledStatus);
    EEPROM.commit();
    delay(250);
  }
}

void connectToWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Terhubung");
}

void sendGetRequest(int nilaiSensor, int statusLampu) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = serverUrl + "?nilai_sensor=" + String(nilaiSensor) + "&status_lampu=" + String(statusLampu);
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.println(http.getString());
    } else {
      Serial.println("Error on HTTP request");
    }
    http.end();
  } else {
    connectToWiFi();
  }
}

void handleLdrReading() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillisKirim >= intervalKirim) {
    previousMillisKirim = currentMillis;
    int ldrValue = analogRead(pinLdr);
    sendGetRequest(ldrValue, ledStatus);
    Serial.println("Data dikirim ke server.");
  }
}

void handleRestart() {
  if (millis() >= intervalRestart) {
    Serial.println("Restarting ESP...");
    ESP.restart();
  }
}

void displayTimer() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillisDisplay >= 1000) {
    previousMillisDisplay = currentMillis;
    int ldrValue = analogRead(pinLdr);
    Serial.print("Timer kirim data: ");
    Serial.print((currentMillis - previousMillisKirim) / 1000);
    Serial.print(" | Timer restart: ");
    Serial.print((intervalRestart - currentMillis) / 1000);
    Serial.print(" | Nilai LDR: ");
    Serial.println(ldrValue);
  }
}