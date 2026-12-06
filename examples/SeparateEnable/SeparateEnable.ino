// Separate enable wiring. Copyright (c) Luis Llamas.
// SPDX-License-Identifier: Apache-2.0
// Both enables are still switched together by Enable() and Disable().
#include <BTS7960.h>

#if defined(ARDUINO_ARCH_ESP32)
const uint8_t LEFT_EN_PIN = 25;
const uint8_t RIGHT_EN_PIN = 33;
const uint8_t LEFT_PWM_PIN = 26;
const uint8_t RIGHT_PWM_PIN = 27;
#elif defined(ARDUINO_ARCH_ESP8266)
const uint8_t LEFT_EN_PIN = 5;
const uint8_t RIGHT_EN_PIN = 12;  // NodeMCU D6
const uint8_t LEFT_PWM_PIN = 4;
const uint8_t RIGHT_PWM_PIN = 14;
#else
const uint8_t LEFT_EN_PIN = 8;
const uint8_t RIGHT_EN_PIN = 7;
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
  static BTS7960 motorController(LEFT_EN_PIN, RIGHT_EN_PIN,
                                LEFT_PWM_PIN, RIGHT_PWM_PIN);
  motorController.Disable();
  motorController.Stop();
  motorController.Enable();
  motorController.TurnRight(128);
  delay(2000);
  motorController.Stop();
  delay(1000);
  motorController.Disable();
  delay(2000);
}
