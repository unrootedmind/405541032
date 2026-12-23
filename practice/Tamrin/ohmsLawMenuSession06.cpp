#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    int option{};

    cout << "gozine mored nazar ra entekhab konid:\n1: jaryan | 2: tavan | 0: khorooj\n";
    while (cin >> option && option != 0)
    {
        switch (option)
        {
        case 1: {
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
                cerr << "volatzh na motabar ast\n";
                break;
            }

            else if (voltage < 0) {
                cerr << "volatzh manfi ast!\n";
                break;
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
                cerr << "moghavemat na motabar ast\n";
                break;
            }

            else if (resistance == 0 || resistance < 0) {
                cerr << "moghavemat manfi ya barabr 0 ndarim!\n";
                break;
            }

            double current = voltage/resistance;
            double currentMilliAmp = current * 1000;

            cout << fixed << setprecision(3);
            cout << "meghdar jaryan barabar ba " << current << " A va " << currentMilliAmp << " mA ast\n";

            break;
        }
        case 2:{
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
                cerr << "volatzh na motabar ast\n";
                break;
            }

            else if (voltage < 0) {
                cerr << "volatzh manfi ast!\n";
                break;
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
                cerr << "moghavemat na motabar ast\n";
                break;
            }

            else if (resistance == 0 || resistance < 0) {
                cerr << "moghavemat manfi ya barabr 0 ndarim!\n";
                break;
            }

            double current = voltage/resistance;
            double power = voltage * current;

            cout << fixed << setprecision(3);
            cout << "meghdar tavan barabar ba " << power << " W ast\n";

            break;
        }
        default:
            cout << "gozine na motabar\n";
            break;
        }

        cout << "gozine mored nazar ra entekhab konid:\n1: jaryan | 2: tavan | 0: khorooj\n";
    }

    return 0;
}