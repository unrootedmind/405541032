#include <iostream>
using namespace std;

int main() {
    int option{};
    cout << "gozine mored nazar ra entekhab konid:\n1: jaryan | 2: tavan | 0: khorooj\n";
    
    while (cin >> option && option != 0)
    {
        switch (option)
        {
        case 1:
            cout << "mohasebe jaryan\n" ;
            break;
        case 2:
            cout << "mohasebe tavan\n" ;
            break;
        default:
            cout << "gozine na motabr\n";
            break;
        }
        cout << "gozine mored nazar ra entekhab konid:\n1: jaryan | 2: tavan | 0: khorooj\n";
    }

    return 0;
}