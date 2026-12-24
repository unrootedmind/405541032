#include <iostream>
#include <array>
using namespace std;

int main() {
    array<double, 4> resistors{12 ,24 ,6.5 ,12.5};
    double seriesResistor = {};
    double movaziResistor = {};

    for (double resistorCalc : resistors) {
        seriesResistor = seriesResistor + resistorCalc;
        movaziResistor = movaziResistor + ( 1.0 / resistorCalc );
    }

    double makoossaziResistor = 1.0 / movaziResistor;

    cout << "moghavemat noe seri: " << seriesResistor << " Ohm ast\n";
    cout << "moghavemat noe movazi: " << makoossaziResistor << " Ohm ast\n";

    array<double, 2> testMovaziResistors{220,220};
    double testMovaziResistor = {};
    for (double resistorCalc : testMovaziResistors) {
        testMovaziResistor = testMovaziResistor + ( 1.0 / resistorCalc );
    }
    double makoossaziTestResistor = 1.0 / testMovaziResistor;
    cout << "moghavemat haye mosavi agr be soorat movazi baste shvand moghavemat an ha barabar ba: " << makoossaziTestResistor << " Ohm ast\n";
    return 0;
}