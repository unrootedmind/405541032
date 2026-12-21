#include <iostream>
using namespace std;

int main() {
    int adad{};
    cout << "yek adad vared konid: ";
    cin >> adad;

    if (adad > 0) {
        cout << "adad mosbat ast" << endl;
    } else if (adad < 0) {
        cout << "adad manfi ast" << endl;
    } else {
        cout << "adad sefr ast" << endl;
    }

}
