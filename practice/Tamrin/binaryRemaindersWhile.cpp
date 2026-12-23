#include <iostream>
using namespace std;

int main() {
    int number{};
    cout << "yek adad sahih vared konird: ";
    cin >> number;

    while (number < 0)
    {
        cout << number % 2;
        number = number / 2;
    }
    return 0;
}