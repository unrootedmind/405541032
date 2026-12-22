#include <iostream>
using namespace std;

int main() {
    int adad{};
    cout << "yek adad vared konid: ";
    cin >> adad;

    bool failed = cin.fail();
    if (failed == 1) {
        cerr << "vooroodi na motabar ast";
        return 1;
    }

    else {
        cout << "3 barab adad shoma " << adad * 3 << " ast.";
        return 0;
    }
}