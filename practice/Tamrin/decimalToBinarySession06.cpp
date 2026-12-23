#include <iostream>
#include <string> 
#include <cmath>
using namespace std;

int main() {
    int number{};
    string binary{};

    cout << "yek adad sahih vared konird: ";
    cin >> number;

    bool numberFaild = cin.fail();
    if (numberFaild == 1) {
        cerr << "meghdar na motabar ast" ;
        return 1;
    }
    bool numberFinite = isfinite(number);

    if (numberFinite == 0) {
        cerr << "adad na motabar ast";
        return 1;
    }

    else if (number < 0) {
        cerr << "adad vared shode manfi ast";
        return 1;
    }
    if (number == 0) {
        cout << "0" ;
        return 1;
    }
    while (number > 0)
    {
        binary = to_string(number % 2) + binary;
        number = number / 2;
    }
    cout << binary;

    return 0;
}