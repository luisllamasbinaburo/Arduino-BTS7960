// Record the real controller's GPIO commands and export an animated SVG.
// SPDX-License-Identifier: Apache-2.0
#include <BTS7960.h>
#include "FakeArduino.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
struct Phase
{
    std::string label;
    uint64_t start;
    int enable;
    int left;
    int right;
};
std::vector<Phase> phases;
void hold(const char* label)
{
    phases.push_back({label, FakeArduino::timeUs(), FakeArduino::value(8),
                      FakeArduino::value(9), FakeArduino::value(10)});
    delay(1000);
}
double x(uint64_t time)
{
    return 190.0 + 850.0 * static_cast<double>(time) / static_cast<double>(FakeArduino::timeUs());
}
void writeSvg(const std::string& path)
{
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot write " + path);
    out << std::fixed << std::setprecision(3);
    out << R"(<svg xmlns="http://www.w3.org/2000/svg" width="1100" height="570" viewBox="0 0 1100 570" role="img" aria-labelledby="title desc">
<title id="title">BTS7960 GPIO command sequence</title>
<desc id="desc">The real library drives left PWM at 128, brakes, drives right PWM at 192, brakes and disables the bridge. Lines show commanded duty, not motor speed or PWM carrier pulses.</desc>
<style>
text{font-family:system-ui,-apple-system,Segoe UI,sans-serif;fill:#dce7f3}
.small{font-size:13px;fill:#93a9bf}.label{font-size:15px;font-weight:600}
.cursor{animation:scan 12s linear infinite}@keyframes scan{to{transform:translateX(850px)}}
@media(prefers-reduced-motion:reduce){.cursor{animation:none}}
</style>
<rect width="1100" height="570" rx="24" fill="#0e1929"/>
<text x="40" y="53" font-size="28" font-weight="700">From commands to pin signals</text>
<text x="40" y="82" class="small">Recorded from src/BTS7960.cpp with a host Arduino HAL</text>
<rect x="40" y="106" width="1020" height="307" rx="16" fill="#162438"/>
)";
    const uint8_t pins[] = {8, 9, 10};
    const char* names[] = {"EN (both)", "L_PWM", "R_PWM"};
    const char* colors[] = {"#a3b6ff", "#48d5b3", "#ffc36a"};
    for (int row = 0; row < 3; ++row)
    {
        const double base = 205 + row * 90;
        out << "<text x=\"64\" y=\"" << base - 25 << "\" class=\"label\">" << names[row] << "</text>\n";
        out << "<text x=\"64\" y=\"" << base - 4 << "\" class=\"small\">" << (row == 0 ? "LOW / HIGH" : "duty 0..255") << "</text>\n";
        out << "<path d=\"M190 " << base << "H1040 M190 " << base - 52 << "H1040\" stroke=\"#2b3c52\" fill=\"none\"/>\n";
        double lastY = base;
        out << "<path d=\"M190 " << base;
        for (const auto& event : FakeArduino::events())
        {
            if (event.pin != pins[row] || (event.kind != FakeArduino::Kind::Digital && event.kind != FakeArduino::Kind::Pwm)) continue;
            const int duty = row == 0 ? event.value * 255 : event.value;
            lastY = base - 52.0 * duty / 255.0;
            out << "H" << x(event.timeUs) << "V" << lastY;
        }
        out << "H1040\" stroke=\"" << colors[row] << "\" stroke-width=\"3\" fill=\"none\" stroke-linejoin=\"round\"/>\n";
    }
    for (const auto& phase : phases)
    {
        out << "<path d=\"M" << x(phase.start) << " 130V402\" stroke=\"#40516a\" stroke-dasharray=\"3 6\" opacity=\".6\"/>\n";
    }
    out << "<path class=\"cursor\" d=\"M190 125V403\" stroke=\"#ffffff\" opacity=\".55\" stroke-width=\"2\"/>\n";
    const double cardWidth = 158;
    for (size_t i = 0; i < phases.size(); ++i)
    {
        const double left = 40 + static_cast<double>(i) * 172;
        const auto& phase = phases[i];
        out << "<rect x=\"" << left << "\" y=\"432\" width=\"" << cardWidth << "\" height=\"77\" rx=\"10\" fill=\"#1b2c42\"/>\n";
        out << "<text x=\"" << left + 12 << "\" y=\"458\" class=\"label\">" << phase.label << "</text>\n";
        out << "<text x=\"" << left + 12 << "\" y=\"482\" class=\"small\">EN " << phase.enable << " / L " << phase.left << " / R " << phase.right << "</text>\n";
    }
    out << R"(<text x="40" y="545" class="small">Each phase lasts 1 s. The 100 us direction interval is included in the trace. Duty is not motor speed.</text>
</svg>
)";
    if (!out) throw std::runtime_error("Failed while writing " + path);
}
void writeCsv(const std::string& path)
{
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot write " + path);
    out << "time_us,operation,pin,value\n";
    const char* kinds[] = {"pinMode", "digitalWrite", "analogWrite", "delayMicroseconds"};
    for (const auto& event : FakeArduino::events())
    {
        out << event.timeUs << ',' << kinds[static_cast<int>(event.kind)] << ',';
        if (event.kind != FakeArduino::Kind::Wait) out << static_cast<int>(event.pin);
        out << ',' << event.value << '\n';
    }
    if (!out) throw std::runtime_error("Failed while writing " + path);
}
}
int main(int argc, char** argv)
{
    try
    {
        const std::string directory = argc > 1 ? argv[1] : "docs/images";
        FakeArduino::reset();
        BTS7960 motor(8, 9, 10);
        motor.Disable();
        motor.Stop();
        hold("Coast");
        motor.Enable();
        motor.TurnLeft(128);
        hold("Left 50%");
        motor.Stop();
        hold("Brake");
        motor.TurnRight(192);
        hold("Right 75%");
        motor.Stop();
        hold("Brake");
        motor.Disable();
        hold("Coast");
        writeSvg(directory + "/signals.svg");
        writeCsv(directory + "/signals.csv");
        std::cout << "Wrote signals.svg and signals.csv to " << directory << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
