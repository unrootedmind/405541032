#include <iostream>
#include <string>
using namespace std;

int main() {
    double resistance{};
    double sum{};
    string continueQuestion{};
    cout << "meghdar moghavemat mored nazar baraye mohasebe vared konid: ";
    cin >> resistance;
    sum = resistance;

    while (true)
    {
        cout << "majmoe meghdar feli moghavemat : " << sum << " ast...\n";
        cout << "mikhahid edame dahid?\n";
        cin >> continueQuestion;
        
        if (continueQuestion == "yes" || continueQuestion == "bale"){
            cout << "meghdar moghavemat jadaid baraye mohasebe vared konid: ";
            cin >> resistance;
            sum = sum + resistance ;
        }
        else {
            break;
        }
    }
}