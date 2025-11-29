#ifndef __PUBSUB_H__
#define __PUBSUB_H__

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFiClient.h>
#include "power.h"

#ifndef MQTT_SERVER
#define MQTT_SERVER "mqtt.covwatch.net"
#endif

#ifndef MQTT_PORT
#define MQTT_PORT 1889
#endif

#ifndef SENSOR_ID
#define SENSOR_ID 2
#endif


/**
 * MQTT PubSub
 * Command: biokustik/monitoring/BIO-0001/cmd/value
 * Response: biokustik/monitoring/BIO-0001/response/value
 * 
 */

namespace PUBSUB
{

  WiFiClient espClient;
  PubSubClient client(espClient);
  char cmd[150] = "biokustik/monitoring/BIO-%04d/cmd/value";
  char response[150] = "biokustik/monitoring/BIO-%04d/response/value";
  char client_id[150] = "BIO-%4d";

  void sendResponse(const char *value)
  {
    char topic[150];
    sprintf(topic, PUBSUB::response, SENSOR_ID);
    client.publish(topic, value);
  }

  void handleTurnOff(String message)
  {
    if (message.startsWith("POWER_OFF="))
    {
      // get number
      int value = message.substring(10).toInt();
      Power::lastPower = millis() + value * 1000;
      Serial.print("Power off in ");
      Serial.print(value);
      Serial.println(" seconds");
      char response[150];
      sprintf(response, "Power off in %d seconds", value);
      sendResponse(response);
    }
  }

  void handleTurnOn(String message)
  {
    if (message.startsWith("POWER_ON"))
    {
      Power::lastPower = 0;
      Serial.println("Power on");
      sendResponse("Power on");
    }
  }

  void callback(char *topic, byte *payload, unsigned int length)
  {
    Serial.print("Message arrived [");
    Serial.print(topic);
    Serial.print("] ");

    String message = "";
    for (unsigned int i = 0; i < length; i++)
    {
      Serial.print((char)payload[i]);
      message += (char)payload[i];
    }
    Serial.println();

    // Routing
    handleTurnOff(message);
    handleTurnOn(message);
  }

  void updateProperty(const char *property, const char *value)
  {
    char topic[150];
    sprintf(topic, "biokustik/pc/BIO-%04d/properties/%s/value", SENSOR_ID, property);
    client.publish(topic, value);
  }

  void init()
  {
    client.setServer(MQTT_SERVER, MQTT_PORT);
    client.setCallback(callback);
  }

  void subscribe()
  {
    char topic[150];
    sprintf(topic, PUBSUB::cmd, SENSOR_ID);
    client.subscribe(topic);
  }

  void reconnect()
  {
    while (!client.connected())
    {
      Serial.print("Attempting MQTT connection...");
      char client_id[150];
      sprintf(client_id, PUBSUB::client_id, SENSOR_ID);
      if (client.connect(client_id))
      {
        Serial.println("connected");
        subscribe();
      }
      else
      {
        Serial.print("failed, rc=");
        Serial.print(client.state());
        Serial.println(" try again in 5 seconds");
        delay(5000);
      }
    }
  }

  void loop()
  {
    client.loop();
  }
}

#endif
