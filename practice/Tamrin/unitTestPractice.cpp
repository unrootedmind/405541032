#include <iostream>
#include <cassert>
#include <cmath>
using namespace std;

bool close(double number1, double number2) {
    return abs(number1 - number2) <= 1e-4;
}

double current(double voltage, double resistance) {
    return voltage / resistance;
}

int main() {
    double voltage{};
    double resistance{};

    double index1 = current(12, 100);
    bool ok1 = close(index1, 0.12);
    assert(ok1);

    double index2 = current(24, 10);
    bool ok2 = close(index2, 2.4);
    assert(ok2);

    double index3 = current(3.33, 30);
    bool ok3 = close(index3, 0.111);
    assert(ok3);   

    cout << "Tests passed\n";
    return 0;
}