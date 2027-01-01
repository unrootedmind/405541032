#include <iostream>
using namespace std;

int main() {
    double* rPtr = new double(150.0);

    cout << "meghdar heap " << *rPtr << " ohm ast.\n";
    *rPtr = 450;
    cout << "meghdar heap " << *rPtr << " ohm ast.\n";

    delete rPtr;
    rPtr = nullptr;

    if (rPtr == nullptr) {
        cout << "memory ba movafaghit pak shode ast.";
    }
    return 0;
}