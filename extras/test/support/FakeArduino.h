// Shared recorder for host tests and signal diagrams.
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Arduino.h"
#include <vector>
namespace FakeArduino
{
enum class Kind { Mode, Digital, Pwm, Wait };
struct Event
{
    Kind kind;
    uint8_t pin;
    int value;
    uint64_t timeUs;
};
void reset();
void clearEvents();
const std::vector<Event>& events();
int value(uint8_t pin);
int mode(uint8_t pin);
uint64_t timeUs();
}
