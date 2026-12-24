#include <iostream>
#include <array>
using namespace std;

int main() {
    array<double, 5> price{120000 ,245000 ,15000 ,65000 ,125000};
    double sum = 0.0;
    for (double itemPrice : price) {
        sum = sum + itemPrice;
    }
    double minPrice = price[0];
    double maxPrice = price[0];

    for (double baresiGheymat : price) {
        if (baresiGheymat < minPrice) {
            minPrice = baresiGheymat;
        }
        if (baresiGheymat > maxPrice) {
            maxPrice = baresiGheymat;
        }
    }

    cout << "geran tarin kala :" << maxPrice << " tooman ast \n";
    cout << "arzan tarin kala :" << minPrice << " tooman ast \n"; 

    double avreage = sum/price.size();
    cout << "majmoe gheymat kalahaye shoma barabr ba :" << sum << " tooman\nva miangin gheymat anga: " << avreage << " tooman ast\n";

    return 0;
}