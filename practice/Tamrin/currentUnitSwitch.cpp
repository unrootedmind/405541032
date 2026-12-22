#include <iostream>
using namespace std;

int main() {
    double current{};
    char vahed{};

    cout << "jaryan mored nazar ra entekhab konid: ";
    cin >> current;
    cout << "meghdar khoroji barabr ba A bashad ya mA? (A --> A or a / mA --> M or m)";
    cin >> vahed;

    switch (vahed)
    {
        case 'a':
        case 'A':
            cout << current << "A";
            break;
        case 'm':
        case 'M':
            cout << current*1000 << "mA";
            break;
        default:
            cout << "entekhab namotabar";
            break;
    }
    return 0;
}
