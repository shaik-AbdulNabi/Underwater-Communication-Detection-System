#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <HTTPClient.h>

// ---------- LCD ----------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------- UART ----------
#define RXD2 16
#define TXD2 17

// ---------- BUZZER ----------
#define BUZZER_PIN 23

// ---------- WiFi ----------
const char* ssid = "UNDERWATER";
const char* password = "underwater";

// ---------- ThingSpeak ----------
String apiKey = "J5XIBJHY0WNS92KV";
const char* server = "http://api.thingspeak.com/update";

// ---------- Timing ----------
unsigned long lastThingSpeakUpdate = 0;
const unsigned long thingSpeakInterval = 15000;   // 15 seconds

// ---------- Received Data ----------
String rxData = "";

// Latest values stored globally
int aD = 0, bD = 0, cD = 0;
int aS = 0, bS = 0, cS = 0;
int metal = 0;

// ---------- Function Declarations ----------
void processData(String data);
void uploadThingSpeak();
int extractValue(String data, String key);
int extractNthValue(String data, String key, int n);

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  Serial2.begin(1200, SERIAL_8N1, RXD2, TXD2);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // I2C LCD start
  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Receiver Ready");
  delay(1500);
  lcd.clear();

  // WiFi connect
  WiFi.begin(ssid, password);
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected");
  delay(1000);
  lcd.clear();
}

// ---------- Loop ----------
void loop() {

  // -------- Receive data from TX --------
  while (Serial2.available()) {
    char c = Serial2.read();

    if (c == '\n') {
      processData(rxData);
      rxData = "";
    } else {
      rxData += c;
    }
  }

  // -------- Upload to ThingSpeak every 15 sec --------
  if (millis() - lastThingSpeakUpdate >= thingSpeakInterval) {
    lastThingSpeakUpdate = millis();
    uploadThingSpeak();
  }
}

// ---------- Process Incoming Data ----------
void processData(String data) {

  // Example expected format:
  // A D:45 S:1 B D:38 S:0 C D:29 S:1 M:0

  aD = extractValue(data, "A D:");
  bD = extractValue(data, "B D:");
  cD = extractValue(data, "C D:");

  aS = extractNthValue(data, "S:", 1);
  bS = extractNthValue(data, "S:", 2);
  cS = extractNthValue(data, "S:", 3);

  metal = extractValue(data, "M:");

  Serial.println("----- RX DATA -----");
  Serial.println(data);
  Serial.print("A D: "); Serial.print(aD); Serial.print("  A S: "); Serial.println(aS);
  Serial.print("B D: "); Serial.print(bD); Serial.print("  B S: "); Serial.println(bS);
  Serial.print("C D: "); Serial.print(cD); Serial.print("  C S: "); Serial.println(cS);
  Serial.print("Metal: "); Serial.println(metal);

  // Ignore if all are zero
  if (aD == 0 && bD == 0 && cD == 0) {
    return;
  }

  // ---------- LCD Display ----------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("A:");
  lcd.print(aD);
  lcd.print(",");
  lcd.print(aS);

  lcd.print(" B:");
  lcd.print(bD);
  lcd.print(",");
  lcd.print(bS);

  lcd.setCursor(0, 1);
  lcd.print("C:");
  lcd.print(cD);
  lcd.print(",");
  lcd.print(cS);

  lcd.print(" M:");
  lcd.print(metal);

  // ---------- Buzzer Condition ----------
  bool abnormal = (aD < 30 || bD < 30 || cD < 30 || metal == 1);

  if (abnormal) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// ---------- Upload to ThingSpeak ----------
void uploadThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi Disconnected. Reconnecting...");
    WiFi.begin(ssid, password);

    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
      delay(500);
      Serial.print(".");
    }

    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("\nWiFi reconnect failed");
      return;
    }

    Serial.println("\nWiFi reconnected");
  }

  HTTPClient http;
  String url = server;

  url += "?api_key=" + apiKey;
  url += "&field1=" + String(aD);
  url += "&field2=" + String(aS);
  url += "&field3=" + String(bD);
  url += "&field4=" + String(bS);
  url += "&field5=" + String(cD);
  url += "&field6=" + String(cS);
  url += "&field7=" + String(metal);

  Serial.println("Uploading to ThingSpeak...");
  Serial.println(url);

  http.begin(url);
  int httpCode = http.GET();

  Serial.print("ThingSpeak Response Code: ");
  Serial.println(httpCode);

  if (httpCode > 0) {
    String payload = http.getString();
    Serial.print("Server Response: ");
    Serial.println(payload);
  }

  http.end();
}

// ---------- Extract First Value ----------
int extractValue(String data, String key) {
  int index = data.indexOf(key);
  if (index == -1) return 0;

  index += key.length();

  while (index < data.length() && data[index] == ' ') index++;

  String number = "";
  while (index < data.length() && isDigit(data[index])) {
    number += data[index++];
  }

  return number.toInt();
}

// ---------- Extract Nth S: Value ----------
int extractNthValue(String data, String key, int n) {
  int index = -1;

  for (int i = 0; i < n; i++) {
    index = data.indexOf(key, index + 1);
    if (index == -1) return 0;
  }

  index += key.length();

  while (index < data.length() && data[index] == ' ') index++;

  String num = "";
  while (index < data.length() && isDigit(data[index])) {
    num += data[index++];
  }

  return num.toInt();
}