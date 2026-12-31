#include <iostream>
using namespace std;

int main(){
    double sum = 0.0;
    double jadval[2][2] {
        {5.5,2},
        {1.5,-2}
    };

    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 2; c++) {
            cout << jadval[r][c] << " \n";
            sum = sum + jadval[r][c];
        }
    }
    cout << "majmoe deraye haye matris " << sum << "\n";

    return 0;
}