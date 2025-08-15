#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define MQTT_VERSION MQTT_VERSION_3_1_1

// WiFi credentials
const char* ssid = "AFHZ";
const char* password = "afh5113SZZ471333";

// MQTT broker details
const char* mqtt_server = "192.168.1.149";
const int mqtt_port = 1883;
const char* mqtt_topic = "health_data";

WiFiClient espClient;
PubSubClient client(espClient);

// Reference data arrays
const char* hospitals[][3] = {
  {"h001", "San Francisco General", "555-123-4567"},
  {"h002", "New York Presbyterian", "555-234-5678"},
  {"h003", "Chicago Medical Center", "555-345-6789"}
};
const int numHospitals = 3;

const char* doctors[][5] = {
  {"d001", "h001", "Dr. John Smith", "Cardiology", "555-111-2222"},
  {"d002", "h001", "Dr. Alice Brown", "General Practice", "555-222-3333"},
  {"d003", "h002", "Dr. Bob Johnson", "Neurology", "555-333-4444"},
  {"d004", "h002", "Dr. Emma Wilson", "Pediatrics", "555-444-5555"},
  {"d005", "h003", "Dr. Sarah Davis", "Cardiology", "555-555-6666"}
};
const int numDoctors = 5;

const char* patients[][4] = {
  {"p001", "Jane Doe", "555-666-7777", "123-45-6789"},
  {"p002", "Mike Smith", "555-777-8888", "234-56-7890"},
  {"p003", "Emily Jones", "555-888-9999", "345-67-8901"},
  {"p004", "Tom Brown", "555-999-0000", "456-78-9012"},
  {"p005", "Lisa Wilson", "555-000-1111", "567-89-0123"}
};
const int numPatients = 5;

const char* devices[][4] = {
  {"dev001", "Pulse Oximeter", "Wearable", "1"},
  {"dev002", "Heart Monitor", "Monitor", "1"},
  {"dev003", "Blood Pressure Cuff", "Wearable", "0"},
  {"dev004", "Oxygen Sensor", "Sensor", "1"},
  {"dev005", "Fitness Tracker", "Wearable", "1"}
};
const int numDevices = 5;

const char* routingTable[][3] = {
  {"r001", "dev001", "d001"},
  {"r002", "dev002", "d002"},
  {"r003", "dev003", "d003"},
  {"r004", "dev004", "d004"},
  {"r005", "dev005", "d005"}
};
const int numRouting = 5;

// Counter for generating unique records
unsigned long recordCount = 0;

// Function prototypes
void sendReferenceData();
void sendToMqtt(JsonDocument& doc, String table);
String generateRandomRecord();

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

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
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
  randomSeed(analogRead(0)); // Initialize random seed
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  sendReferenceData();
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Generate and send one record every 5 seconds
  String json = generateRandomRecord();
  StaticJsonDocument<512> doc;
  deserializeJson(doc, json);
  sendToMqtt(doc, "records");
  delay(5000); // Publish every 5 seconds
}

void sendReferenceData() {
  // Send hospital data
  for (int i = 0; i < numHospitals; i++) {
    JsonDocument doc;
    doc["table"] = "hospital";
    doc["hospital_id"] = hospitals[i][0];
    doc["locat"] = hospitals[i][1];
    doc["phone"] = hospitals[i][2];
    sendToMqtt(doc, "hospital");
    delay(100);
  }

  // Send doctors data
  for (int i = 0; i < numDoctors; i++) {
    JsonDocument doc;
    doc["table"] = "doctors";
    doc["doctor_id"] = doctors[i][0];
    doc["hospital_id"] = doctors[i][1];
    doc["full_name"] = doctors[i][2];
    doc["speciality"] = doctors[i][3];
    doc["phone"] = doctors[i][4];
    sendToMqtt(doc, "doctors");
    delay(100);
  }

  // Send patients data
  for (int i = 0; i < numPatients; i++) {
    JsonDocument doc;
    doc["table"] = "patient";
    doc["patient_id"] = patients[i][0];
    doc["patient_name"] = patients[i][1];
    doc["phone"] = patients[i][2];
    doc["gov_id"] = patients[i][3];
    sendToMqtt(doc, "patient");
    delay(100);
  }

  // Send devices data
  for (int i = 0; i < numDevices; i++) {
    JsonDocument doc;
    doc["table"] = "device";
    doc["device_id"] = devices[i][0];
    doc["device_name"] = devices[i][1];
    doc["device_type"] = devices[i][2];
    doc["device_status"] = (strcmp(devices[i][3], "1") == 0);
    sendToMqtt(doc, "device");
    delay(100);
  }

  // Send routing_table data
  for (int i = 0; i < numRouting; i++) {
    JsonDocument doc;
    doc["table"] = "routing_table";
    doc["rout_id"] = routingTable[i][0];
    doc["device_id"] = routingTable[i][1];
    doc["doctor_id"] = routingTable[i][2];
    sendToMqtt(doc, "routing_table");
    delay(100);
  }
}

String generateRandomRecord() {
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  
  JsonObject obj = arr.createNestedObject();
  obj["table"] = "records";

  // Random patient_id
  int patientIdx = random(0, numPatients);
  obj["patient_id"] = patients[patientIdx][0];

  // Random device_id
  int deviceIdx = random(0, numDevices);
  obj["device_id"] = devices[deviceIdx][0];

  // Timestamp
  char ts[25];
  unsigned long seconds = millis() / 1000;
  snprintf(ts, sizeof(ts), "2025-08-14T%02d:%02d:%02dZ", 
           (seconds / 3600) % 24, (seconds / 60) % 60, seconds % 60);
  obj["ts"] = ts;

  // Heart rate, blood oxygen, blood pressure
  obj["heart_rate"]   = 60.0 + ((float)random(0, 4000)) / 100.0;
  obj["blood_oxygen"] = 90.0 + ((float)random(0, 1000)) / 100.0;
  obj["blood_pressure"] = String(random(110, 130)) + "/" + String(random(70, 90));

  // Coordinates
  JsonObject coords = obj.createNestedObject("coordinates");
  coords["lon"] = -122.5 + ((float)random(0, 2000)) / 10000.0;
  coords["lat"] = 37.7 + ((float)random(0, 1000)) / 10000.0;

  String json;
  serializeJson(doc, json);
  return json;
}



void sendToMqtt(JsonDocument& doc, String table) {
  if (!client.connected()) {
    reconnect();
  }
  char buffer[256];
  size_t n = serializeJson(doc, buffer);
  Serial.print("Publishing data (");
  Serial.print(table);
  Serial.print("): ");
  Serial.println(buffer);
  client.publish(mqtt_topic, buffer, n);
}