#ifndef __INTERNET_H__
#define __INTERNET_H__

#include <Arduino.h>

#ifdef ESP32

#else
#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#endif

namespace Internet
{
#ifdef ESP32
  WiFiMulti wifiMulti;
#else
  ESP8266WiFiMulti wifiMulti;
#endif
  void init()
  {
  }

  void addAP(const char *ssid, const char *password)
  {
    wifiMulti.addAP(ssid, password);
  }

  void reconnect()
  {
    while (wifiMulti.run() != WL_CONNECTED)
    {
      Serial.println(".");
      delay(1000);
    }
  }
}

#endif