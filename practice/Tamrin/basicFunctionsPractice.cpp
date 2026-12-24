#include <iostream>
using namespace std;

int current(double voltage ,double resistance) {
    return voltage / resistance;
}

int main() {
    double voltage{};
    double resistance{};

    cout << "neghdar voltage va moghavemat ra vared konid: \n";
    cout << "voltage: ";
    cin >> voltage;
    cout << "moghavemat: ";
    cin >> resistance;
    
    double indexCurrent = current(voltage,resistance);
    cout << "meghdar jarayan : " << indexCurrent << " A ast" ; 
}