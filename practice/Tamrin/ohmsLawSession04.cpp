#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    double voltage{} ,resistance{};
    cout << "meghdar voltazh va moghavemat ra bar hasb si vared konid \n";

    cout << "voltazh :";
    cin >> voltage;
    bool voltageFail = cin.fail();

    if (voltageFail == 1) {
        cerr << "vooroodi na motabar ast";
        return 1;
    }

    bool voltageFinite = isfinite(voltage);
    if (voltageFinite == 0) {
        cerr << "volatzh na motabar ast";
        return 1;
    }

    else if (voltage < 0) {
        cerr << "volatzh manfi ast!";
        return 1;
    }

    cout << "moghavemat :";
    cin >> resistance;
    bool resistanceFail = cin.fail();

    if (resistanceFail == 1) {
        cerr << "vooroodi na motabar ast";
        return 1;
    }

    bool resistanceFinite = isfinite(resistance);
    if (resistanceFinite == 0) {
        cerr << "moghavemat na motabar ast";
        return 1;
    }

    else if (resistance == 0 || resistance < 0) {
        cerr << "moghavemat manfi ya barabr 0 ndarim!";
        return 1;
    }

    double current = voltage/resistance;
    double currentMilliAmp = current * 1000;
    double power = voltage * current;

    cout << fixed << setprecision(3);
    cout << "meghdar jaryan barabar ba " << current << "A va " << currentMilliAmp << "mA ast\nva meghdar tavan barabr ba " << power << " W ast" ;
    return 0;
}