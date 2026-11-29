// =====================================================
// MODUL 10 - CHALLENGE LEVEL 1 (Dasar)
// ESP32 (Wokwi) + DHT22 + LED  <->  broker.emqx.io  <->  Node-RED Dashboard
// =====================================================
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ---------- GANTI dengan NIM kamu ----------
#define NIM "2410010159"

// ---------- Konfigurasi ----------
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
const char* MQTT_HOST = "broker.emqx.io";
const int   MQTT_PORT = 1883;

// ---------- Topik MQTT (prefix iot/[NIM]/) ----------
const char* T_SUHU       = "iot/" NIM "/sensor/suhu";
const char* T_LED_CMD    = "iot/" NIM "/aktuator/led";
const char* T_LED_STATUS = "iot/" NIM "/status/led";

// ---------- Pin ----------
#define DHT_PIN  15
#define DHT_TYPE DHT22
#define LED_PIN  2

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

bool ledOn = false;
unsigned long lastPublish = 0;
const unsigned long PUBLISH_INTERVAL = 5000;  // 5 detik

// Kirim status LED ke broker (feedback ke dashboard)
void publishLedStatus() {
  const char* s = ledOn ? "ON" : "OFF";
  mqtt.publish(T_LED_STATUS, s, true);  // retained
  Serial.printf("[PUB] %s -> %s\n", T_LED_STATUS, s);
}

// Dipanggil saat ada pesan masuk dari broker
void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg;
  for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  msg.trim();
  msg.toUpperCase();
  Serial.printf("[SUB] %s <- %s\n", topic, msg.c_str());

  if (strcmp(topic, T_LED_CMD) == 0) {
    if (msg == "ON")       ledOn = true;
    else if (msg == "OFF") ledOn = false;
    else return;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    publishLedStatus();
  }
}

void connectWifi() {
  Serial.print("Connecting WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println(" terhubung");
}

void connectMqtt() {
  while (!mqtt.connected()) {
    String cid = String("esp32-") + NIM + "-" + String((uint32_t)esp_random(), HEX);
    Serial.printf("Connecting MQTT (%s)... ", cid.c_str());
    if (mqtt.connect(cid.c_str())) {
      Serial.println("OK");
      mqtt.subscribe(T_LED_CMD);
      publishLedStatus();
    } else {
      Serial.printf("gagal rc=%d, coba lagi 2 detik\n", mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  dht.begin();

  connectWifi();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWifi();
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastPublish >= PUBLISH_INTERVAL) {
    lastPublish = now;
    float t = dht.readTemperature();
    if (isnan(t)) {
      Serial.println("Gagal baca DHT22");
      return;
    }
    char buf[16];
    dtostrf(t, 1, 1, buf);
    mqtt.publish(T_SUHU, buf);
    Serial.printf("[PUB] %s -> %s\n", T_SUHU, buf);
  }
}
