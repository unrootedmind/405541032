#include <iostream>
using namespace std;

int main() {
    double meghdar[2][3] = {
        {3.5, 9.0, 4.2},
        {6.0, 2.5, 8.1}
    };

    for (int c = 0; c < 3; c++) {
        double maxVal = meghdar[0][c];

        for (int r = 0; r < 2; r++) {
            if (meghdar[r][c] > maxVal) {
                maxVal = meghdar[r][c];
            }
        }

        cout << "sotoon " << c << " bishtarin meghdar = " << maxVal << "\n";
    }

    return 0;
}