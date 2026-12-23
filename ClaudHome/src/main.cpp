
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <OneWire.h>
#include "secrets.h"
#include <DallasTemperature.h>

// put function declarations here:
// int myFunction(int, int);

// sensor and relay pins

const int sensor_pin = 32;
const int light_relay_pin = 33;
const int fan_relay_pin = 26;
OneWire oneWire(sensor_pin);
DallasTemperature sensors(&oneWire);
unsigned long lastPublish = 0;

// username  and  password

const char* mqtt_username = MQTT_USERNAME;
const char* mqtt_password = MQTT_PASSWORD;



// client id

const char* client_id = MQTT_CLIENT_ID;

 
// mqtt

const char* mqtt_server = MQTT_SERVER;
const int mqtt_port = MQTT_PORT;

// wifi

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// mqtt topics (publish)
const char* topic_publish_temp = "gemini_home_esp32_01/temperature";
const char* topic_publish_light = "gemini_home_esp32_01/light";
const char* topic_publish_fan = "gemini_home_esp32_01/fan";

// mqtt topics (subscribe)
const char* topic_subscribe_light = "gemini_home_esp32_01/light/set";
const char* topic_subscribe_fan   = "gemini_home_esp32_01/fan/set";

 

// objects 
WiFiClientSecure espClient;
PubSubClient client(espClient);




// setup wifi
void setup_wifi() {
   // put your setup code here, to run once:
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  // wifi connecting 
  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting MQTT...");
    if (client.connect(client_id, mqtt_username, mqtt_password)) {
      Serial.println("connected");
      client.subscribe(topic_subscribe_light);
      client.subscribe(topic_subscribe_fan);
      
    } else {
      Serial.print("failed, rc=");
      Serial.println(client.state());
      delay(5000);
    }
  }
}

void mqtt_callback(char* topic, byte* payload, unsigned int length) {
  String cmd = "";
  for (unsigned int i = 0; i < length; i++) {
    cmd += (char)payload[i];
  }
  cmd.trim();
  cmd.toLowerCase();

  String t = String(topic);
  if (t == topic_subscribe_light) {
    if (cmd == "on") {
      digitalWrite(light_relay_pin, LOW);   // Active-LOW ON
    } else if (cmd == "off") {
      digitalWrite(light_relay_pin, HIGH);  // Active-LOW OFF
    }
  } else if (t == topic_subscribe_fan) {
    if (cmd == "on") {
      digitalWrite(fan_relay_pin, LOW);     // Active-LOW ON
    } else if (cmd == "off") {
      digitalWrite(fan_relay_pin, HIGH);    // Active-LOW OFF
    }
  }
}

 


void setup() {
  setup_wifi();
  espClient.setInsecure();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(mqtt_callback);
  sensors.begin();
  pinMode(light_relay_pin, OUTPUT);
  digitalWrite(light_relay_pin, HIGH);
  pinMode(fan_relay_pin,OUTPUT);
  pinMode(fan_relay_pin,HIGH);
  
  
}

 


void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  if (millis() - lastPublish > 5000) {
    lastPublish = millis();

    sensors.requestTemperatures();
    float tempC = sensors.getTempCByIndex(0);



    if (tempC != DEVICE_DISCONNECTED_C) {
      Serial.print("Temperature: ");
      Serial.print(tempC);
      Serial.println(" °C");
      client.publish(topic_publish_temp, String(tempC).c_str());
    } else {
      Serial.println("Error: DS18B20 disconnected!");
    }

    String lightState = (digitalRead(light_relay_pin) == LOW) ? "ON" : "OFF";
    String fanState = (digitalRead(fan_relay_pin) == LOW) ? "ON" : "OFF";
    client.publish(topic_publish_light, lightState.c_str());
    client.publish(topic_publish_fan, fanState.c_str());


  }
}
