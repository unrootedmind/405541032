#include <iostream>
using namespace std;

int main() {
    double resistance = 12.5;
    double* rPtr = &resistance;

    cout << "mehdar moghavemat " << resistance << " ast.\n";
    cout << "makan moteghayer moghavemat " << rPtr << " ast.\n";

    *rPtr = 20.5;
    cout << "mehdar moghavemat jadid " << resistance << " ast.\n";

    return 0;
}