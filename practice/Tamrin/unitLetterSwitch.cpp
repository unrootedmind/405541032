#include <iostream>
using namespace std;

int main() {
    char vahed{};
    cout << "yek yeka vared konid: ";
    cin >> vahed;

    switch (vahed)
    {
    case 'v':
    case 'V':
        cout << "volt";
        break;
    case 'a':
    case 'A':
        cout << "amper";
        break;
    case 'm':
    case 'M':
        cout << "metr";
        break;
    case 'g':
    case 'G':
        cout << "geram";
        break;
    default:
        cout << "na motabar";
        break;
    }
    return 0;
}