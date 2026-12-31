#include <iostream>
using namespace std;


void printResistance(const double& resistance) {
    cout << "meghdar moghavemat: " << resistance << " ohm ast.\n";
}


int main() {
    double resistance = 100.0;
    double* rPtr = nullptr;

    if (rPtr != nullptr) {
        cout << "meghdar moghavemat feli: " << resistance << " ohm ast.\n";
    }
    else {
        cout << "meghdar rPtr null ast. khadar!\n";
    }

    rPtr = &resistance;

    if (rPtr != nullptr) {
        *rPtr = 220.0;
        printResistance(resistance);
    }
    else {
        cout << "meghdar rPtr null ast. khadar!\n";
    }
    double& rRef = resistance;
    rRef = 330.0;
    printResistance(*rPtr);
    return 0;
}