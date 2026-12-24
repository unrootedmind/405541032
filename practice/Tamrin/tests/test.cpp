#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
using namespace std;

bool close(double number1, double number2) {
    return abs(number1 - number2) <= 1e-9 * max({1.0, abs(number1), abs(number2)});
}

// tavabe jalase 7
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

// tavabe jalase 9
bool areValidResistors(const array<double, 3>& resistors) {
    for (double r : resistors) {
        if (!isfinite(r) || r <= 0) {
            return false;
        }
    }
    return true;
}

double calcSeries(const array<double, 3>& resistors) {
    double sumResistorSeris = {};
    for (double resistorCalc : resistors) {
        sumResistorSeris = sumResistorSeris + resistorCalc;
    }
    return sumResistorSeris;
}

double calcMovazi(const array<double, 3>& resistors) {
    double sumResistorMovazi = {};
    for (double resistorCalc : resistors) {
        sumResistorMovazi = sumResistorMovazi + (1.0 / resistorCalc);
    }
    return 1.0 / sumResistorMovazi;
}

int main() {
    //  azmoon jalse 8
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

    // azmoon jalse 9
    array<double, 3> normalResistors{100, 200, 200};
    assert(areValidResistors(normalResistors) == true);
    assert(close(calcSeries(normalResistors), 500.0));
    assert(close(calcMovazi(normalResistors), 50.0));

    array<double, 3> equalResistors{300, 300, 300};
    assert(close(calcMovazi(equalResistors), 100.0));

    array<double, 3> zeroResistor{100, 0, 200};
    array<double, 3> negativeResistor{100, -50, 200};
    assert(areValidResistors(zeroResistor) == false);
    assert(areValidResistors(negativeResistor) == false);

    cout << "tamam test ha dorost ast.\n";
    return 0;
}
