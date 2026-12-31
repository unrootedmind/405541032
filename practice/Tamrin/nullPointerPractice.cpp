#include <iostream>
using namespace std;

int main() {
    double* rPtr = nullptr;

    if (rPtr != nullptr) {
        cout << "meghdar moghavemat: " << *rPtr << " ohm ast.\n";
    }

    else {
        cout << "meghdar rptr null ast. khadar!\n";
    }
    
    double resistance = 12.5;
    rPtr = &resistance;

    if (rPtr != nullptr) {
        cout << "meghdar moghavemat: " << *rPtr << " ohm ast.\n";
        cout << "makan moteghayer moghavemat " << rPtr << " ast.\n";
        *rPtr = 20.5;
        cout << "mehdar moghavemat jadid " << resistance << " ast.\n";
    }
    return 0;
}