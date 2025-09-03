#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "The_Thiraphat_WIFI_2.4G";
const char* password = "Room181148";
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

#define LED1 16
#define LED2 17

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  client.setServer(mqttServer, mqttPort);
  client.setCallback(callback);
  setup_wifi(); 
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    digitalWrite(LED1, LOW);
  }
  Serial.println("");
  Serial.println("WiFi connected");
  digitalWrite(LED1, HIGH);
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    digitalWrite(LED2, LOW);
    Serial.print("Attempting MQTT connection...");
    if (client.connect("tan666", "", "" )) {
      Serial.println("mqtt connected");
      digitalWrite(LED2, HIGH);
      client.subscribe("Tan3/room1");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("MQTT: topic=");
  Serial.println(topic);
  payload[length] = 0;
  Serial.print("MQTT: payload=");
  Serial.println((char*) payload);

  if (strcmp(topic, "Tan3/room1") == 0) {
    if (payload[0] == '0') {  
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      client.publish("init_revert", "0");
      Serial.println("OFF");
    }
    if (payload[0] == '1') {  
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      client.publish("init_revert", "1");
      Serial.println("ON");
    }
    if (payload[0] == '2') {  
      Serial.println("BLINK BOTH LEDs");
      for (int i = 0; i < 10; i++) { // กระพริบ 5 ครั้ง
        digitalWrite(LED1, HIGH);
        digitalWrite(LED2, HIGH);
        delay(100);
        digitalWrite(LED1, LOW);
        digitalWrite(LED2, LOW);
        delay(100);
      }
      client.publish("init_revert", "2");
    }
    if (payload[0] == '3') {  
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      client.publish("init_revert", "3");
      Serial.println("BOTH OFF");
    }
  }
}