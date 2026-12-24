#include <iostream>
#include <array>
using namespace std;

int main() {
    array<double, 7> damayeHafte{-3, 0, 1, -2, 2, 6, 2};

    double minTemperature = damayeHafte[0];
    double maxTemperature = damayeHafte[0];

    for (double damayeHarRooz : damayeHafte) {
        if (damayeHarRooz < minTemperature) {
            minTemperature = damayeHarRooz;
        }
        if (damayeHarRooz > maxTemperature) {
            maxTemperature = damayeHarRooz;
        }
    }

    cout << "sard tarin damaye hafte :" << minTemperature << " darje C ast \n";
    cout << "garm tarin damaye hafte :" << maxTemperature << " darje C ast \n";
    return 0;
}