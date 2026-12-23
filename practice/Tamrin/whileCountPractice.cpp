#include <iostream>
using namespace std;

int main() {
    int range{};
    cout << "adad shomarande ra vared konid: ";
    cin >>  range;

    bool numberFailed = cin.fail();
    if (numberFailed == 1) {
        cerr << "meghdar vared shode namotabar ast.";
        return 1;
    }

    while (range < 0)
    {
        cout << range << "\n";
        range--;
    }
    
}