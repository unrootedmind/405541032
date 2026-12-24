#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void printMenu(){
    cout << "gozine mored nazar ra entekhab konid:\n1: jaryan | 2: tavan | 0: khorooj\n";
}
void printSeparator() {
    cout << "---------------------------------------\n";
}

bool isValidVoltage(double voltage){
    return isfinite(voltage) && voltage >= 0;
}
bool isValidResistance(double resistance) {
    return isfinite(resistance) && resistance > 0;
}
double calCurrent(double voltage, double resistance){
    return voltage / resistance;
}
double ampToMilliAmp(double current){
    return current * 1000;
}
double calPower(double voltage, double current){
    return voltage * current;
}

int main() {
    int option{};
    printMenu();

    while (cin >> option && option != 0)
    {
        switch (option)
        {
        case 1: {
            double voltage{} ,resistance{};
            cout << "meghdar voltazh va moghavemat ra bar hasb si vared konid \n";

            cout << "voltazh :";
            cin >> voltage;
            if (cin.fail()) {
                cerr << "vooroodi na motabar ast\n";
                return 1;
            }
            if (isValidVoltage(voltage) == 0){
                cerr << "voltage namotabar ya manfi ast\n";
                break;
            }

            cout << "moghavemat :";
            cin >> resistance;
            if (cin.fail()) {
                cerr << "vooroodi na motabar ast\n";
                return 1;
            }
            if (isValidResistance(resistance) == 0){
                cerr << "moghavemat namotabar ya barabar 0 ast!\n";
                break;
            }

            cout << fixed << setprecision(3);
            double current = calCurrent(voltage,resistance);
            double milliAmp = ampToMilliAmp(current);

            cout << "meghdar jaryan barabar ba " << current << " A ast\n";
            printSeparator();
            cout << "meghdar jaryan ba hasb milli amper barabar ba " << milliAmp << " mA ast\n";
            
            break;
        }
        case 2:{
            double voltage{} ,resistance{};
            cout << "meghdar voltazh va moghavemat ra bar hasb si vared konid \n";

            cout << "voltazh :";
            cin >> voltage;
            if (cin.fail()) {
                cerr << "vooroodi na motabar ast\n";
                return 1;
            }
            if (isValidVoltage(voltage) == 0){
                cerr << "voltage namotabar ya manfi ast\n";
                break;
            }

            cout << "moghavemat :";
            cin >> resistance;
            if (cin.fail()) {
                cerr << "vooroodi na motabar ast\n";
                return 1;
            }
            if (isValidResistance(resistance) == 0){
                cerr << "moghavemat namotabar ya barabar 0 ast!\n";
                break;
            }

            cout << fixed << setprecision(3);
            double current = calCurrent(voltage,resistance);
            double power = calPower(voltage,current);

            cout << "meghdar tavan barabar ba " << power << " W ast\n";
            
            break;
        }

        default:
            cout << "gozine na motabar\n";
            break;
        }
        printSeparator();
        printMenu();
    }

    return 0;
}