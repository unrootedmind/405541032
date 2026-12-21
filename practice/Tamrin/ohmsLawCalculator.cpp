#include <iostream>
using namespace std;

int main() {
    double voltage{} ,resistance{};

    cout << "meghdar voltazh va moghavemat ra bar hasb si vared konid \n";
    cout << "voltazh :";
    cin >> voltage;
    cout << "moghavemat :";
    cin >> resistance;
    
    double current = voltage/resistance;
    cout << "meghdar jaryan barabar ba " << current << " amper ast";

    return 0;
}
