/***************************************************
Copyright (c) 2019 Luis Llamas
(www.luisllamas.es)
Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License
 ****************************************************/

// Wire both L_EN and R_EN to EN_PIN. Use an external motor supply and common GND.
#include <BTS7960.h>

#if defined(ARDUINO_ARCH_ESP32)
const uint8_t EN_PIN = 25;
const uint8_t LEFT_PWM_PIN = 26;
const uint8_t RIGHT_PWM_PIN = 27;
#elif defined(ARDUINO_ARCH_ESP8266)
const uint8_t EN_PIN = 5;          // NodeMCU D1
const uint8_t LEFT_PWM_PIN = 4;    // NodeMCU D2
const uint8_t RIGHT_PWM_PIN = 14;  // NodeMCU D5
#else
const uint8_t EN_PIN = 8;
const uint8_t LEFT_PWM_PIN = 9;
const uint8_t RIGHT_PWM_PIN = 10;
#endif

void setup()
{
#if defined(ARDUINO_ARCH_ESP8266)
  analogWriteRange(255);  // Also supports ESP8266 cores older than 3.0.
#endif
}

void loop()
{
  // A local static object configures the GPIO after the Arduino core starts.
  static BTS7960 motorController(EN_PIN, LEFT_PWM_PIN, RIGHT_PWM_PIN);
  motorController.Disable();
  motorController.Stop();
  motorController.Enable();

  for (int duty = 0; duty <= 255; duty += 5)
  {
    motorController.TurnLeft(static_cast<uint8_t>(duty));
    delay(30);
  }
  for (int duty = 255; duty >= 0; duty -= 5)
  {
    motorController.TurnLeft(static_cast<uint8_t>(duty));
    delay(30);
  }
  motorController.Stop();
  delay(1000);  // Let the motor stop before reversing; adapt to your load.

  for (int duty = 0; duty <= 255; duty += 5)
  {
    motorController.TurnRight(static_cast<uint8_t>(duty));
    delay(30);
  }
  for (int duty = 255; duty >= 0; duty -= 5)
  {
    motorController.TurnRight(static_cast<uint8_t>(duty));
    delay(30);
  }
  motorController.Stop();
  delay(1000);
  motorController.Disable();
  delay(3000);
}
