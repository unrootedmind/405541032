#include <iostream>
using namespace std;

void printSeparator() {
    cout << "---------------------------------------\n";
}
void toMilliAmpCopy(double value) {
    value = value * 1000;
}
void toMilliAmpRef(double& value) {
    value = value * 1000;
}

int main() {
    double current{0.25};
    cout << "meghdar avalie: " << current << "A ast\n";

    printSeparator();

    toMilliAmpCopy(current);
    cout << "bad az Copy (bedoon &): " << current << "A ast\n";

    printSeparator();

    toMilliAmpRef(current);
    cout << "ba &: " << current << "mA ast\n";

    return 0;
}