#include <iostream>
using namespace std;

int main() {
    double pi = 3.14;
    double shoa{};
    cout << "shoa mad nazar khod ra vared konid :";
    cin >> shoa;

    if (shoa < 0){
        cout << "shoa manfi nadarim";
    }
    else if (shoa == 0){
        cout << "dayre ba shoa 0 vojood nadard";
    }
    else {
        double mohit = shoa*2*pi;
        double masahat = (shoa*shoa)*pi;
    
        cout << "mohit barabar ba " << mohit << " ast va masahat barabar ba " << masahat << " ast";
    }

}
