#include <iostream>
using namespace std;

double current(double voltage ,double resistance) {
    return voltage / resistance;
}
double ampToMilliAmp(double current) {
    return current * 1000;
}
double milliAmpToAmp(double ampToMilliAmp) {
    return ampToMilliAmp / 1000;
}
double voltage(double current, double resistance) {
    return current * resistance;
}
int main() {
    double userVoltage{};
    double userResistance{};

    cout << "neghdar voltage va moghavemat ra vared konid: \n";
    cout << "voltage: ";
    cin >> userVoltage;
    cout << "moghavemat: ";
    cin >> userResistance;
    
    double indexCurrent = current(userVoltage,userResistance);
    cout << "meghdar jarayan : " << indexCurrent << " A ast\n" ;

    double indexAmpToMilliAmp = ampToMilliAmp(indexCurrent);
    cout << "meghdar jarayan : " << indexAmpToMilliAmp << " mA ast\n" ;

    double indexMilliAmpToAmp = milliAmpToAmp(indexAmpToMilliAmp);
    cout << "meghdar jarayan : " << indexMilliAmpToAmp << " A ast\n" ;

    double indexVoltage = voltage(indexCurrent, userResistance);
    cout << "meghdar voltazh : " << indexVoltage << " V ast\n" ;

    return 0;
}