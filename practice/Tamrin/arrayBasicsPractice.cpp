#include <iostream>
#include <array>
using namespace std;

int main() {
    cout << "trtib dars haye shoma:\nriazi fizik farsi shimi ast\n";
    array<double ,4> nomre{17, 16.25, 20, 19.5};
    cout << "nomre dars riazi shoma : " << nomre[0] << " ast\n";
    cout << "nomre dars shimi shoma : " << nomre[3] << " ast\n";
    nomre[1] = 18;
    cout << "nomre dars fizik shoma + emtiaz hal tamrin : " << nomre[1] << " ast\n";
    cout << "tedad dars ha: " << nomre.size() << "asr.\n";
}