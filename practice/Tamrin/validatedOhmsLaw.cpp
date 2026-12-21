#include <iostream>
using namespace std;

int main() {
    double voltage{} ,resistance{};

    cout << "meghdar voltazh va moghavemat ra bar hasb si vared konid \n";
    cout << "voltazh :";
    cin >> voltage;
    cout << "moghavemat :";
    cin >> resistance;
    
    if (voltage < 0) {
        cout << "volatzh manfi ast!";
    }

    else if (resistance == 0 || resistance < 0) {
        cout << "moghavemat manfi ya barabr 0 ndarim!";
    }
    else {
        double current = voltage/resistance;
        cout << "meghdar jaryan barabar ba " << current << " amper ast";
    }
    return 0;
}
