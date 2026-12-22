#include <iostream>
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
    
    else if (resistance == 0 || resistance < 0) {
        cerr << "moghavemat manfi ya barabr 0 ndarim!";
        return 1;
    }

    double current = voltage/resistance;
    cout << "meghdar jaryan barabar ba " << current << " amper ast";

    return 0;
}