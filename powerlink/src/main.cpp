
#define SENSOR_ID 2

#include <Arduino.h>
#include "internet.h"
#include "pubsub.h"
#include "power.h"

void setup()
{

  Serial.begin(115200);
  Power::init();

  Internet::init();
  Internet::addAP("Biokustik", "internetsuper");
  Internet::addAP("Jadah Tempe", "enakbanget");
  Internet::reconnect();

  PUBSUB::init();
  PUBSUB::reconnect();

}

void loop()
{
  Internet::reconnect();
  PUBSUB::reconnect();
  PUBSUB::loop();

  // Update Properties
  static unsigned long lastUpdateProperties = 0;
  if (millis() - lastUpdateProperties > 1000 * 10)
  {
    lastUpdateProperties = millis();
    PUBSUB::updateProperty("active", "true");
    PUBSUB::updateProperty("ssid", WiFi.SSID().c_str());
    PUBSUB::updateProperty("rssi", String(WiFi.RSSI()).c_str());
  }

  Power::loop();
  delay(1);
}