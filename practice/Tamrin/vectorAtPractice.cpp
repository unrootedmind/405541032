#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<double> resistors = {100.0, 220.0, 330.0};
    int indexNumber{};

    cout << "kodam index mad nazar shoma ast? :";
    cin >> indexNumber;
    
    cout << "dar index " << indexNumber << " meghdar " << resistors.at(indexNumber) << " voojood darad.\n";
    return 0;
}