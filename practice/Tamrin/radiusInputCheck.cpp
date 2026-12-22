#include <iostream>
using namespace std;

int main() {
    double shoa{};
    cout << "shoa dayere ra vared konid: ";
    cin >> shoa;
    bool failed = cin.fail();
    
    if (failed == 1) {
        cerr << "meghdar vared shode namorabar ast";
        return 1;
    }

    else if (shoa < 0) {
        cerr << "shoa nemitavanad manfi bashad";
        return 1;
    }
    
    double mohit = shoa*2*3.14;
    double masahat = shoa*shoa*3.14;

    cout << "mohit dayere shoma barabar ba "<< mohit <<" ast va\n" << "masahat dayere shoma barabar ba "<< masahat <<" ast";
    return 0;
}