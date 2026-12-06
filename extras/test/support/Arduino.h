// Minimal host HAL for the real library. SPDX-License-Identifier: Apache-2.0
#pragma once
#include <cstdint>
constexpr uint8_t LOW = 0;
constexpr uint8_t HIGH = 1;
constexpr uint8_t OUTPUT = 1;
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t value);
void analogWrite(uint8_t pin, int value);
void delayMicroseconds(unsigned int duration);
void delay(unsigned long duration);
