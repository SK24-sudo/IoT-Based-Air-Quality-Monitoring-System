#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// DHT22
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// MQ135
#define MQ135_PIN 34

// SDS011 UART
#define RX2 16
#define TX2 17
HardwareSerial sdsSerial(2);

// RGB LED
#define RED 25
#define GREEN 26
#define BLUE 27

// WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT
const char* mqtt_server = "broker.emqx.io";
const char* mqtt_topic = "airquality/node1/data";

WiFiClient espClient;
PubSubClient client(espClient);

float pm25 = 0;
float pm10 = 0;

bool newPMData = false;

// Common-anode RGB LED
void setColor(bool r, bool g, bool b) {
  digitalWrite(RED, !r);
  digitalWrite(GREEN, !g);
  digitalWrite(BLUE, !b);
}

// WiFi connection
void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());
}

// MQTT connection
void reconnectMQTT() {

  while (!client.connected()) {

    Serial.print("Connecting to MQTT...");

    if (client.connect("AirNode1-ESP32")) {
      Serial.println("Connected!");
    } else {
      Serial.print("Failed, state: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

// SDS011 UART frame reader
void readSDS011() {

  static byte frame[10];
  static int index = 0;

  while (sdsSerial.available()) {

    byte incoming = sdsSerial.read();

    // Find frame header
    if (index == 0) {
      if (incoming == 0xAA) {
        frame[index++] = incoming;
      }
      continue;
    }

    // Validate command byte
    if (index == 1 && incoming != 0xC0) {

      index = 0;

      if (incoming == 0xAA) {
        frame[index++] = incoming;
      }

      continue;
    }

    frame[index++] = incoming;

    // Complete frame
    if (index == 10) {

      byte checksum = 0;

      for (int i = 2; i <= 7; i++) {
        checksum += frame[i];
      }

      if (frame[9] == 0xAB && frame[8] == checksum) {

        pm25 = ((frame[3] << 8) | frame[2]) / 10.0;
        pm10 = ((frame[5] << 8) | frame[4]) / 10.0;

        newPMData = true;
      }

      index = 0;
    }
  }
}

void setup() {

  Serial.begin(115200);

  dht.begin();

  sdsSerial.begin(9600, SERIAL_8N1, RX2, TX2);

  pinMode(MQ135_PIN, INPUT);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);

  setColor(0, 0, 0);

  connectWiFi();

  client.setServer(mqtt_server, 1883);

  Serial.println("Air Quality Monitoring Started!");
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();

  readSDS011();

  static unsigned long lastPublish = 0;

  // Publish every second
  if (millis() - lastPublish >= 1000 && newPMData) {

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    int gas = analogRead(MQ135_PIN);

    if (isnan(temperature) || isnan(humidity)) {

      Serial.println("DHT22 reading error!");

      newPMData = false;
      lastPublish = millis();

      return;
    }

    String status;

    // GOOD
    if (pm25 <= 30 && pm10 <= 50) {

      status = "GOOD";
      setColor(0, 1, 0);
    }

    // MODERATE
    else if (pm25 <= 60 && pm10 <= 100) {

      status = "MODERATE";
      setColor(1, 1, 0);
    }

    // POOR
    else {

      status = "POOR";
      setColor(1, 0, 0);
    }

    char payload[250];

    snprintf(payload, sizeof(payload),
      "{\"temp\":%.1f,\"hum\":%.1f,\"gas\":%d,\"pm25\":%.1f,\"pm10\":%.1f,\"status\":\"%s\"}",
      temperature, humidity, gas, pm25, pm10, status.c_str());

    Serial.println("\n----- AIR QUALITY DATA -----");

    Serial.print("Temperature: ");
    Serial.println(temperature);

    Serial.print("Humidity: ");
    Serial.println(humidity);

    Serial.print("MQ135: ");
    Serial.println(gas);

    Serial.print("PM2.5: ");
    Serial.println(pm25);

    Serial.print("PM10: ");
    Serial.println(pm10);

    Serial.print("Air Quality: ");
    Serial.println(status);

    Serial.print("MQTT Payload: ");
    Serial.println(payload);

    if (client.publish(mqtt_topic, payload)) {
      Serial.println("MQTT Published Successfully!");
    } else {
      Serial.println("MQTT Publish Failed!");
    }

    newPMData = false;
    lastPublish = millis();
  }
}