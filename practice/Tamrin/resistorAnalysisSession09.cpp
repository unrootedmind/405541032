#include <iostream>
#include <array>
#include <cmath>
using namespace std;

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
    double reverseResistor{};
    for (double resistorCalc : resistors) {
        sumResistorMovazi = sumResistorMovazi + ( 1.0 / resistorCalc );
    }
    reverseResistor = 1.00 / sumResistorMovazi;
    return reverseResistor;
}

int main() {
    array<double, 3> resistors{};
    cout <<"meghdar moghavemat haye mored nazar ra bae hasb ohm vared konid :\n";
    for (int i = 0; i < 3; i++) {
            cin >> resistors[i];
        bool resistorsInput = cin.fail();
        if (resistorsInput == 1) {
            cerr << "meghdar voroodi namotabar ast.\n";
            return 1;
        }
    }
    if (areValidResistors(resistors) == 0) {
        cerr << "meghdar moghavemat voroodi koochak tar az sefr ya namotabar ast.\n";
        return 1;
    }

    double seriesResistor = calcSeries(resistors);
    double movaziResistor = calcMovazi(resistors);

    cout << "moghavemat noe seri moghavemat ha : " << seriesResistor << " Ohm ast\n";
    cout << "moghavemat noe movazi moghavemat ha : " << movaziResistor << " Ohm ast\n";
    return 0;
}