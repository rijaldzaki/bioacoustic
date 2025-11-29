#ifndef __POWER_H__
#define __POWER_H__

#include <Arduino.h>

#ifndef POWER_PIN
#define POWER_PIN 13
#endif

namespace Power

{

  unsigned long lastPower = 0;

  void init()
  {
    pinMode(POWER_PIN, OUTPUT);
    digitalWrite(POWER_PIN, LOW);
  }

  void on()
  {
    digitalWrite(POWER_PIN, LOW);
  }

  void off()
  {
    digitalWrite(POWER_PIN, HIGH);
  }

  void check()
  {
    if (millis() < lastPower)
    {
      off();
    }
    else
    {
      on();
    }
  }
  void loop()
  {
    check();
    if (Serial.available() > 0)
    {
      String command = Serial.readString();
      if (command.startsWith("POWER_OFF="))
      {
        // get number
        int value = command.substring(10).toInt();
        lastPower = millis() + value * 1000;
        Serial.print("Power off in ");
        Serial.print(value);
        Serial.println(" seconds");
      }
    }
  }
}

#endif