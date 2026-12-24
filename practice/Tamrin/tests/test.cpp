#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
using namespace std;

bool close(double number1, double number2) {
    return abs(number1 - number2) <= 1e-9 * max({1.0, abs(number1), abs(number2)});
}
bool isValidVoltage(double voltage) {
    return isfinite(voltage) && voltage >= 0;
}
bool isValidResistance(double resistance) {
    return isfinite(resistance) && resistance > 0;
}
double calCurrent(double voltage, double resistance) {
    return voltage / resistance;
}
double ampToMilliAmp(double current) {
    return current * 1000;
}
double calPower(double voltage, double current) {
    return voltage * current;
}

int main() {
    double currentNormal = calCurrent(12, 100);
    assert(close(currentNormal, 0.12));

    double milliAmpNormal = ampToMilliAmp(currentNormal);
    assert(close(milliAmpNormal, 120.0));

    double powerNormal = calPower(12, currentNormal);
    assert(close(powerNormal, 1.44));

    assert(isValidVoltage(12) == true);
    assert(isValidResistance(100) == true);
    assert(isValidVoltage(0) == true);

    double currentZero = calCurrent(0, 100);
    assert(close(currentZero, 0.0));

    double powerZero = calPower(0, currentZero);
    assert(close(powerZero, 0.0));

    double currentSmall = calCurrent(12, 1000000);
    assert(close(currentSmall, 0.000012));

    double currentLarge = calCurrent(12, 0.001);
    assert(close(currentLarge, 12000.0));

    assert(isValidResistance(0) == false);
    assert(isValidResistance(-50) == false);
    assert(isValidVoltage(-5) == false);

    cout << "tamam test ha dorost ast.\n";
    return 0;
}
