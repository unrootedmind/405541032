#include <iostream>
using namespace std;

int main() {
    double current = 0.5;
    double& refC = current;

    cout << "megdhar asli jaryan: " << current << "amper ast.\n";

    refC = 12.3;

    cout << "megdhar feli jaryan: " << current << "amper ast.\n";

    return 0;
}