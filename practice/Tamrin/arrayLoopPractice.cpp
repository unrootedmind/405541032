#include <iostream>
#include <array>
#include <string>
using namespace std;

int main() {
    array<string ,7> hafte{"shanbe" ,"yek shanbe" ,"do shanbe" ,"se shanbe" ,"chahar shanbe" ,"panj shanbe" ,"jome"};
    for (string day : hafte) {
        cout << day << "\n";
    }
}