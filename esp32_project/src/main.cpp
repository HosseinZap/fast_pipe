#include <WiFi.h>
#include <ArduinoJson.h> // For JSON creation

#define MQTT_VERSION MQTT_VERSION_3_1_1

#include <PubSubClient.h>


// WiFi credentials
// const char* ssid = "HONOR X9b 5G";
// const char* password = "r32e32r344";

const char* ssid = "HosseinZap";
const char* password = "matp2389";

// MQTT broker details
const char* mqtt_server = "192.168.187.196"; // Example public broker
const int mqtt_port = 1883;
const char* mqtt_topic = "health_data";

WiFiClient espClient;
PubSubClient client(espClient);

// Function to connect to WiFi
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// Function to connect to MQTT broker
void reconnect() {
  // Loop until connected
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    // Create a client ID
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 2 seconds");
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Create JSON object
  StaticJsonDocument<256> doc;

  doc["device_id"] = "esp32-001";

  // Timestamp in ISO8601 UTC format (hardcoded for example)
  doc["timestamp"] = "2025-05-14T18:00:00Z";

  doc["heart_rate"] = 72;
  doc["steps"] = 1500;
  doc["temperature"] = 36.5;
  doc["latitude"] = 48.8566;
  doc["longitude"] = 2.3522;

  char buffer[256];
  size_t n = serializeJson(doc, buffer);

  Serial.print("Publishing data: ");
  Serial.println(buffer);

  client.publish(mqtt_topic, buffer, n);

  delay(5000); // Publish every 5 seconds
}