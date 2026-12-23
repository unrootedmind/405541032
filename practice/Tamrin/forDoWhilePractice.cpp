#include <iostream>
using namespace std;

int main() {
    int count{};
    do {
        cout << "tedad moghavemat ra vared konid: ";
        cin >> count;
    } while (count <= 0);

    double sum{0};
    for (int i{1}; i <= count; i++) {
        double resistance{};

        cout << "meghdar moghavemat " << i << " ra vared konid: ";
        cin >> resistance;

        if (resistance <= 0) {
            cout << "meghdar na motabar ast\n";
            continue;
        }

        sum = sum + resistance;
    }

    cout << "majmoe nahae barabar ba " << sum << " ohm ast \n";

    return 0;
}