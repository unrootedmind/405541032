#include <iostream>
using namespace std;

int main() {
    double nomreh{};
    cout << "nomre khod ra ba ashar vared konid: ";
    cin >> nomreh;
    
    if (nomreh > 20 || nomreh < 0){
        cout << "nomreh na motabar ast";
    }
    else if (nomreh >= 10 && nomreh <= 20){
        cout << "tabrik shoma ghabool shodid";
    }
    else {
        cout << "motasefane rad shodid";
    }
}

// shbie tamrin to vidio 
