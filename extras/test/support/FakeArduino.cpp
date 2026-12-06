// SPDX-License-Identifier: Apache-2.0
#include "FakeArduino.h"
#include <array>
namespace
{
std::array<int, 256> values{};
std::array<int, 256> modes{};
std::vector<FakeArduino::Event> logEvents;
uint64_t clockUs = 0;
}
namespace FakeArduino
{
void reset()
{
    values.fill(0);
    modes.fill(-1);
    logEvents.clear();
    clockUs = 0;
}
void clearEvents() { logEvents.clear(); }
const std::vector<Event>& events() { return logEvents; }
int value(uint8_t pin) { return values[pin]; }
int mode(uint8_t pin) { return modes[pin]; }
uint64_t timeUs() { return clockUs; }
}
void pinMode(uint8_t pin, uint8_t mode)
{
    modes[pin] = mode;
    logEvents.push_back({FakeArduino::Kind::Mode, pin, mode, clockUs});
}
void digitalWrite(uint8_t pin, uint8_t value)
{
    values[pin] = value;
    logEvents.push_back({FakeArduino::Kind::Digital, pin, value, clockUs});
}
void analogWrite(uint8_t pin, int value)
{
    values[pin] = value;
    logEvents.push_back({FakeArduino::Kind::Pwm, pin, value, clockUs});
}
void delayMicroseconds(unsigned int duration)
{
    logEvents.push_back({FakeArduino::Kind::Wait, 0, static_cast<int>(duration), clockUs});
    clockUs += duration;
}
void delay(unsigned long duration) { clockUs += static_cast<uint64_t>(duration) * 1000; }
