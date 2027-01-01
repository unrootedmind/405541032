#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<double> resistors = {100.0,200.0};
    int counter{};
    double newResistor{};
    cout << "tedad moghavemat ha: " << resistors.size() << " ast\nmehdar fazaye feli: " << resistors.capacity() << " ast.\n";

    cout << "tedad moghavemat hayi ke mikhahid ezafe konid: ";
    cin >> counter;

    for (int c = 0; c < counter; c++){
        cout << "maghadir jadid moghavemat mored nazar ra vared konid: ";
        cin >> newResistor;
        resistors.push_back(newResistor);
    }
    
    cout << "tedad moghavemat ha: " << resistors.size() << " ast\nmehdar fazaye feli: " << resistors.capacity() << " ast.\n";

    double sum{};
    for (double r : resistors) {
        sum = sum + r;
    }

     cout << "majmoe meghdar moghavemat ha barabar ba: "<< sum << " ast";

     return 0;
}