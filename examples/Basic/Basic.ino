// Run a motor, brake, then coast. Copyright (c) Luis Llamas.
// SPDX-License-Identifier: Apache-2.0
// Wire both module enable inputs to EN_PIN. See the README for power wiring.
#include <BTS7960.h>

#if defined(ARDUINO_ARCH_ESP32)
const uint8_t EN_PIN = 25;
const uint8_t LEFT_PWM_PIN = 26;
const uint8_t RIGHT_PWM_PIN = 27;
#elif defined(ARDUINO_ARCH_ESP8266)
const uint8_t EN_PIN = 5;
const uint8_t LEFT_PWM_PIN = 4;
const uint8_t RIGHT_PWM_PIN = 14;
#else
const uint8_t EN_PIN = 8;
const uint8_t LEFT_PWM_PIN = 9;
const uint8_t RIGHT_PWM_PIN = 10;
#endif

void setup()
{
#if defined(ARDUINO_ARCH_ESP8266)
  analogWriteRange(255);
#endif
}

void loop()
{
  // Construct after Arduino startup: the constructor configures the GPIO.
  static BTS7960 motorController(EN_PIN, LEFT_PWM_PIN, RIGHT_PWM_PIN);
  motorController.Disable();
  motorController.Stop();
  motorController.Enable();
  motorController.TurnLeft(128);  // About 50% duty, not a measured motor speed.
  delay(2000);
  motorController.Stop();        // Brake while the bridge is enabled.
  delay(1000);
  motorController.Disable();     // Coast with both half-bridges disabled.
  delay(2000);
}
