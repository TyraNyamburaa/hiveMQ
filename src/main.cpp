#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "secret.h"
#include "PubSubClient.h"

const char *SSID = WIFI_SSID;
const char *pass = WIFI_PASSWORD;
const char *mqttBroker = MQTT_BROKER;
const int port = 8883;

const char *mqtt_user = MQTT_USER;
const char *mqtt_password = MQTT_PASSWORD;

WiFiClientSecure tyra;
PubSubClient nyambura(tyra);

void connectMQTT()
{
  tyra.setInsecure();

  nyambura.setServer(mqttBroker, port);

  while (!nyambura.connected())
  {
    String clientId = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    Serial.printf("MQTT: connecting as %s ", clientId.c_str());

    if (nyambura.connect(clientId.c_str(), mqtt_user, mqtt_password))
    {
      Serial.println("-> connected.");
    }
    else
    {
      Serial.printf("-> failed (rc=%d). Retrying in 2s\n", nyambura.state());
      delay(2000);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  delay(100); // Give serial monitor time to open

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, pass);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print("connecting to WiFi.....\n");
  }
  Serial.print("WiFi Connected. IP: ");
  Serial.println(WiFi.localIP());

  connectMQTT();
}

void loop()
{

  nyambura.loop();
  nyambura.publish("Class", "Hello, world");

  delay(2000);
}
