#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <WebSocketsServer.h>

const char* AP_SSID = "ESP32-Pesawat";
const char* AP_PASS = "12345678";      // minimal 8 karakter

const int PIN_BUTTON = 4;
const int PIN_LED    = 2;
const unsigned long SEND_INTERVAL_MS = 25;   // sekitar 40 kali per detik

const int MPU_ADDR = 0x68;
WebSocketsServer ws(81);

float rollDeg = 0, pitchDeg = 0;
unsigned long lastSend = 0;
unsigned long ledUntil = 0;   // LED menyala sampai waktu ini (saat pesawat tabrakan)

int16_t baca16() {
  int16_t hi = Wire.read();
  int16_t lo = Wire.read();
  return (hi << 8) | lo;
}

void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_CONNECTED) Serial.printf("Klien %u tersambung\n", num);
  if (type == WStype_DISCONNECTED) Serial.printf("Klien %u terputus\n", num);
  // Simulator mengirim teks "c" saat pesawat tabrakan -> nyalakan LED 1,5 detik
  if (type == WStype_TEXT && length > 0 && payload[0] == 'c') ledUntil = millis() + 1500;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);

  Wire.begin(21, 22);
  Wire.beginTransmission(MPU_ADDR);        // bangunkan sensor
  Wire.write(0x6B);
  Wire.write(0);
  if (Wire.endTransmission(true) != 0) {
    Serial.println("MPU6050 tidak ditemukan. Cek kabel SDA/SCL dan VCC.");
    while (true) {                         // LED berkedip cepat = sensor bermasalah
      digitalWrite(PIN_LED, !digitalRead(PIN_LED));
      delay(150);
    }
  }
  Serial.println("MPU6050 terdeteksi.");

  WiFi.softAP(AP_SSID, AP_PASS);
  WiFi.setSleep(false);                    // matikan hemat daya WiFi supaya latensi rendah
  Serial.print("WiFi: ");  Serial.println(AP_SSID);
  Serial.print("Alamat WebSocket: ws://");
  Serial.print(WiFi.softAPIP());
  Serial.println(":81");

  ws.begin();
  ws.onEvent(onWsEvent);
}

void loop() {
  ws.loop();
  digitalWrite(PIN_LED, millis() < ledUntil ? HIGH : LOW);   // LED = tanda tabrakan

  unsigned long now = millis();
  if (now - lastSend < SEND_INTERVAL_MS) return;
  lastSend = now;

  // Baca accelerometer langsung lewat I2C (rentang +-2 g, 16384 per g)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);
  float ax = baca16() / 16384.0;
  float ay = baca16() / 16384.0;
  float az = baca16() / 16384.0;

  // Hitung sudut dari accelerometer (sensor diletakkan datar, sumbu X ke depan)
  float r = atan2(ay, az) * 180.0 / PI;
  float p = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

  // Haluskan supaya pesawat tidak bergetar
  // Makin besar angkanya, makin cepat respons tapi makin bergetar (0.25 halus tapi lambat)
  const float ALPHA = 0.5;
  rollDeg  += ALPHA * (r - rollDeg);
  pitchDeg += ALPHA * (p - pitchDeg);

  int boost = (digitalRead(PIN_BUTTON) == LOW) ? 1 : 0;

  if (ws.connectedClients() > 0) {
    char buf[64];
    snprintf(buf, sizeof(buf), "{\"roll\":%.1f,\"pitch\":%.1f,\"boost\":%d}", rollDeg, pitchDeg, boost);
    ws.broadcastTXT(buf);
  }
}
