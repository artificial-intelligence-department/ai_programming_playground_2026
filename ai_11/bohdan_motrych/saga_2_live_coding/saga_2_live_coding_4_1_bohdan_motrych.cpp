#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int hex;
    int w;

    // cin >> hex >> w;

    int decFirst; // !!!
    int decSecond; // !!!

    cin >> decFirst >> decSecond >> w;

    int zones = floor((decSecond > decFirst ? (decSecond - decFirst) : (decFirst - decSecond)) / 1000);
    
    int price = 0;
    switch(zones) {
        case 0:
            price = 3000;
            break;
        case 1:
            price = 5000;
            break;
        case 2:
            price = 8000;
            break;
        case 3:
            price = 8000;
            break;
        default:
            price = 12000;
            break;
    };

    price += 200 * w;

    int oblastFirst = floor(decFirst / 1000);
    int oblastSecond = floor(decSecond / 1000);
    
    if (oblastFirst != oblastSecond) {
        price += 1500;
    }

    cout << decFirst << " " << decSecond << endl;
    cout << zones << endl;
    cout << price << endl;

    return 0;
}