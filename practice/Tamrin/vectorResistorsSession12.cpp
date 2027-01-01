#include <iostream>
#include <cmath>
#include <vector>
using namespace std;

bool areValidResistors(const vector<double>& resistors) {
    for (double r : resistors) {
        if (!isfinite(r) || r <= 0) {
            return false;
        }
    }
    return true;
}
double calcSeries(const vector<double>& resistors) {
    double sumResistorSeris = {};
    for (double resistorCalc : resistors) {
        sumResistorSeris = sumResistorSeris + resistorCalc;
    }
    return sumResistorSeris;
}
double calcMovazi(const vector<double>& resistors) {
    double sumResistorMovazi = {};
    double reverseResistor{};
    for (double resistorCalc : resistors) {
        sumResistorMovazi = sumResistorMovazi + ( 1.0 / resistorCalc );
    }
    reverseResistor = 1.00 / sumResistorMovazi;
    return reverseResistor;
}

int main() {
    vector<double> resistors{};
    int counter{};
    double newResistor{};

    cout << "tedad moghavemat hayi ke mikhahid ezafe konid: ";
    cin >> counter;
    if (cin.fail() || counter < 1 || counter > 1000) {
        cerr << "tedad moghavemat namotabar ast (bayad bein 1 ta 1000 bashad).\n";
        return 1;
    }

    for (int c = 0; c < counter; c++){
        cout << "maghadir jadid moghavemat mored nazar ra vared konid: ";
        cin >> newResistor;
        bool resistorsInput = cin.fail();
        if (resistorsInput == 1) {
            cerr << "meghdar voroodi namotabar ast.\n";
            return 1;
        }
        resistors.push_back(newResistor);
    }

    if (areValidResistors(resistors) == 0) {
        cerr << "meghdar moghavemat voroodi koochak tar az sefr ya namotabar ast.\n";
        return 1;
    }

    double seriesResistor = calcSeries(resistors);
    double movaziResistor = calcMovazi(resistors);

    cout << "moghavemat noe seri moghavemat ha : " << seriesResistor << " Ohm ast.\n";
    cout << "moghavemat noe movazi moghavemat ha : " << movaziResistor << " Ohm ast.\n";

    cout << "avalin moghavemat: " << resistors.at(0) << " ohm ast.\n";
    cout << "akharin moghavemat: " << resistors.at(resistors.size() - 1) << " ohm ast.\n";
    return 0;
}