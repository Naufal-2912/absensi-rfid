#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <PubSubClient.h>

//===================== RFID =====================
#define SS_PIN   21
#define RST_PIN   4
MFRC522 rfid(SS_PIN, RST_PIN);

//===================== BUZZER =====================
#define buzzer 25

//===================== LED =====================
#define red     27
#define yellow  14
#define green   12

//===================== WIFI =====================
const char* ssid = "FALGRAH";
const char* password = "yuloniii";

//===================== MQTT =====================
const char* mqtt_server = "10.101.157.34";   // IP Laptop (Mosquitto + Node-RED)

WiFiClient espClient;
PubSubClient mqttClient(espClient);

//================================================
// Callback MQTT
//================================================

void callback(char* topic, byte* payload, unsigned int length) {

  String pesan = "";

  for (int i = 0; i < length; i++) {
    pesan += (char)payload[i];
  }

  Serial.print("Status : ");
  Serial.println(pesan);

  digitalWrite(yellow, LOW);

  if (pesan == "berhasil") {

    digitalWrite(green, HIGH);
    delay(200);
    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(buzzer, LOW);
    delay(200);
    digitalWrite(green, LOW);

  }

  else if (pesan == "ditolak") {

    digitalWrite(red, HIGH);
    delay(500);
    digitalWrite(buzzer, HIGH);
    delay(700);
    digitalWrite(buzzer, LOW);
    delay(500);
    digitalWrite(red, LOW);

  }

  else if (pesan == "daftar_berhasil") {

    digitalWrite(green, HIGH);

    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(buzzer, LOW);

    delay(700);

    digitalWrite(green, LOW);

  }

  else if (pesan == "daftar_gagal") {

    digitalWrite(red, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(400);
    digitalWrite(buzzer, LOW);

    delay(400);

    digitalWrite(red, LOW);

  }

  digitalWrite(yellow, HIGH);
}

//================================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED)
    return;

  Serial.print("Menghubungkan WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Terhubung");
  Serial.print("IP ESP32 : ");
  Serial.println(WiFi.localIP());
}

void reconnectMQTT() {

  while (!mqttClient.connected()) {

    Serial.print("Menghubungkan MQTT...");

    if (mqttClient.connect("ESP32_RFID")) {

      Serial.println("Berhasil");

      // Subscribe status dari Node-RED
      mqttClient.subscribe("rfid/status");
      Serial.println("Subscribe rfid/status berhasil");

    } else {

      Serial.print("Gagal rc=");
      Serial.print(mqttClient.state());
      Serial.println("Subscribe rfid/status gagal");

      delay(2000);
    }
  }
}

//================================================

void setup() {

  Serial.begin(115200);

  SPI.begin(18, 19, 23, SS_PIN);
  rfid.PCD_Init();

  pinMode(buzzer, OUTPUT);

  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);

  digitalWrite(red, LOW);
  digitalWrite(green, LOW);
  digitalWrite(yellow, HIGH);

  connectWiFi();

  mqttClient.setServer(mqtt_server, 1883);
  mqttClient.setCallback(callback);

  Serial.println("=================================");
  Serial.println("      SISTEM ABSENSI RFID");
  Serial.println("=================================");
  Serial.println("Tempelkan Kartu RFID...");
}

//================================================

void loop() {

  connectWiFi();

  if (!mqttClient.connected()) {
    reconnectMQTT();
  }

  mqttClient.loop();

  // Tidak ada kartu
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  // Gagal membaca kartu
  if (!rfid.PICC_ReadCardSerial()) {

    digitalWrite(yellow, LOW);

    digitalWrite(red, HIGH);
    delay(300);
    digitalWrite(red, LOW);

    digitalWrite(yellow, HIGH);

    return;
  }

  //===================== Buzzer =====================

  digitalWrite(yellow, LOW);

  digitalWrite(buzzer, HIGH);
  delay(100);
  digitalWrite(buzzer, LOW);

  digitalWrite(yellow, HIGH);

  //===================== UID =====================

  String uid = "";

  Serial.print("UID : ");

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {

      Serial.print("0");
      uid += "0";
    }

    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");

    uid += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1)
      uid += " ";
  }

  uid.toUpperCase();

  Serial.println();

  //===================== Kirim MQTT =====================

  String payload =
    "{"
    "\"uid\":\"" + uid + "\""
    "}";

  Serial.print("Mengirim : ");
  Serial.println(payload);

  bool status = mqttClient.publish("rfid/uid", payload.c_str());

  if (status) {

    Serial.println("UID berhasil dikirim ke MQTT");
    Serial.println("Menunggu validasi dari Node-RED...");

} else {

    digitalWrite(yellow, LOW);

    digitalWrite(red, HIGH);
    delay(300);

    digitalWrite(red, LOW);

    digitalWrite(yellow, HIGH);

    Serial.println("Data gagal dikirim ke MQTT");
}

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(1500);
}