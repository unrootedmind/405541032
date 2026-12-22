#include <iostream>
using namespace std;

int main() {
    int rang{};
    cin >> rang;

    switch (rang)
    {
    case 1:
        cout << "ist";
        break;
    case 2:
        cout << "ehtiyat";
        break;
    case 3:
        cout << "boro";
        break;
    default:
        cout << "meghdar namotabar";
        break;
    }
}