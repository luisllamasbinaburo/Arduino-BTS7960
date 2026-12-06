// GPIO regression tests against src/BTS7960.cpp.
// SPDX-License-Identifier: Apache-2.0
#include <BTS7960.h>
#include "FakeArduino.h"
#include <iostream>
#include <stdexcept>
using FakeArduino::Kind;
void check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
void sharedEnable()
{
    BTS7960 motor(8, 9, 10);
    check(FakeArduino::mode(0) == -1, "Shared enable must not configure pin 0");
    check(FakeArduino::events().size() == 3, "Configure exactly three outputs");
    check(FakeArduino::mode(8) == OUTPUT && FakeArduino::mode(9) == OUTPUT &&
          FakeArduino::mode(10) == OUTPUT, "Configure the selected outputs");
    FakeArduino::clearEvents();
    motor.Enable();
    motor.Disable();
    check(FakeArduino::events().size() == 2, "Write the shared enable once per call");
    check(FakeArduino::events()[0].pin == 8 && FakeArduino::events()[0].value == HIGH,
          "Raise shared enable");
    check(FakeArduino::events()[1].pin == 8 && FakeArduino::events()[1].value == LOW,
          "Lower shared enable");
}
void separateEnable()
{
    BTS7960 motor(8, 7, 9, 10);
    check(FakeArduino::events().size() == 4, "Configure four outputs");
    check(FakeArduino::mode(7) == OUTPUT, "Configure right enable");
    motor.Enable();
    check(FakeArduino::value(8) == HIGH && FakeArduino::value(7) == HIGH, "Enable both sides");
    motor.Disable();
    check(FakeArduino::value(8) == LOW && FakeArduino::value(7) == LOW, "Disable both sides");
}
void zeroIsARealPin()
{
    BTS7960 motor(8, 0, 9, 10);
    check(FakeArduino::mode(0) == OUTPUT, "Explicit pin 0 is an output");
    motor.Enable();
    check(FakeArduino::value(0) == HIGH, "Explicit right enable 0 must be raised");
    motor.Disable();
    check(FakeArduino::value(0) == LOW, "Explicit right enable 0 must be lowered");
    BTS7960 shared(0, 11, 12);
    shared.Enable();
    check(FakeArduino::value(0) == HIGH, "Pin 0 also works as shared enable");
}
void directionAndDuty()
{
    BTS7960 motor(8, 9, 10);
    for (int duty = 0; duty <= 255; ++duty)
    {
        motor.TurnLeft(static_cast<uint8_t>(duty));
        check(FakeArduino::value(9) == duty && FakeArduino::value(10) == 0, "Left duty 0..255");
        motor.TurnRight(static_cast<uint8_t>(duty));
        check(FakeArduino::value(10) == duty && FakeArduino::value(9) == 0, "Right duty 0..255");
    }
    check(FakeArduino::value(8) == LOW, "Direction calls do not enable the bridge");
}
void reversalOrder()
{
    BTS7960 motor(8, 9, 10);
    motor.Enable();
    motor.TurnLeft(255);
    FakeArduino::clearEvents();
    const uint64_t start = FakeArduino::timeUs();
    motor.TurnRight(128);
    const auto& log = FakeArduino::events();
    check(log.size() == 3, "Reversal has zero, wait, PWM sequence");
    check(log[0].kind == Kind::Pwm && log[0].pin == 9 && log[0].value == 0,
          "Clear the active side before reversal");
    check(log[1].kind == Kind::Wait && log[1].value == 100, "Keep the 100 us interval");
    check(log[2].kind == Kind::Pwm && log[2].pin == 10 && log[2].value == 128 &&
          log[2].timeUs == start + 100, "Apply right PWM after the interval");
    FakeArduino::clearEvents();
    motor.TurnLeft(64);
    check(log.size() == 3, "Left reversal also has three events");
    check(log[0].pin == 10 && log[0].value == 0 && log[2].pin == 9 && log[2].value == 64,
          "Left reversal clears right PWM first");
    check(log[2].timeUs - log[0].timeUs == 100, "Left reversal also waits 100 us");
}
void stopBrakesWithoutDisabling()
{
    BTS7960 motor(8, 7, 9, 10);
    motor.Enable();
    motor.TurnRight(255);
    FakeArduino::clearEvents();
    motor.Stop();
    check(FakeArduino::value(9) == 0 && FakeArduino::value(10) == 0, "Stop clears both PWM pins");
    check(FakeArduino::value(8) == HIGH && FakeArduino::value(7) == HIGH, "Stop keeps enables high");
    for (const auto& event : FakeArduino::events())
        check(event.kind == Kind::Pwm, "Stop only writes PWM pins");
    motor.Disable();
    motor.Stop();
    check(FakeArduino::value(8) == LOW && FakeArduino::value(7) == LOW, "Stop does not re-enable");
}
void disableRetainsDuty()
{
    BTS7960 motor(8, 9, 10);
    motor.Enable();
    motor.TurnLeft(192);
    motor.Disable();
    check(FakeArduino::value(8) == LOW && FakeArduino::value(9) == 192,
          "Disable retains duty while lowering enable");
    motor.Enable();
    check(FakeArduino::value(9) == 192, "Re-enable retains the previous command");
    motor.Stop();
    motor.Disable();
    motor.Enable();
    check(FakeArduino::value(9) == 0 && FakeArduino::value(10) == 0, "Stop clears retained duty");
}
void independentControllers()
{
    BTS7960 first(8, 9, 10);
    BTS7960 second(4, 5, 6);
    first.Enable();
    first.TurnLeft(100);
    second.Enable();
    second.TurnRight(200);
    second.Stop();
    second.Disable();
    check(FakeArduino::value(8) == HIGH && FakeArduino::value(9) == 100 &&
          FakeArduino::value(10) == 0, "Controllers do not share state");
}
int main()
{
    struct Test { const char* name; void (*run)(); };
    const Test tests[] = {
        {"shared enable leaves pin 0 untouched", sharedEnable},
        {"separate enables", separateEnable},
        {"explicit pin 0", zeroIsARealPin},
        {"direction and full duty range", directionAndDuty},
        {"reversal ordering and delay", reversalOrder},
        {"stop semantics", stopBrakesWithoutDisabling},
        {"disable and retained duty", disableRetainsDuty},
        {"independent controllers", independentControllers}
    };
    int failures = 0;
    for (const auto& test : tests)
    {
        FakeArduino::reset();
        try { test.run(); std::cout << "PASS: " << test.name << '\n'; }
        catch (const std::exception& error)
        {
            ++failures;
            std::cerr << "FAIL: " << test.name << ": " << error.what() << '\n';
        }
    }
    return failures == 0 ? 0 : 1;
}
