#include <iostream>
#include <array>
using namespace std;

int main() {
    array<double, 5> price{120000 ,245000 ,15000 ,65000 ,125000};
    double sum = 0.0;
    for (double itemPrice : price) {
        sum = sum + itemPrice;
    }

    double avreage = sum/price.size();
    cout << "majmoe gheymat kalahaye shoma barabr ba :" << sum << " tooman\nva miangin gheymat anga: " << avreage << " tooman ast\n";

    return 0;
}