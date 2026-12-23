#include <iostream>

using namespace std;

int main() {
    long long art;
    
    while (!(cin >> hex >> art) || art > (1LL*256*256*256*256) || art < 0) {
        cout << "Помилка введення даних" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int number;
    number = art / 256 / 256 / 256;
    cout << number;

    int quantity;
    quantity = art / 256 / 256 % 256;
    cout << " " << quantity << endl;

    int price_kop;
    price_kop = art % (256 * 256);

    int price_hrn = price_kop / 100;
    int kop = price_kop % 100;

    cout << price_hrn << "." << kop << endl;

    int all_hrn = price_hrn * quantity;
    int all_kop = kop * quantity;
    while (all_kop >= 100) {
        all_hrn++;
        all_kop -= 100;
    }
    cout << all_hrn << "." << all_kop << endl;
    
    int category = price_hrn / 100;
    switch (category) {
        case 0:
            cout << "CHEAP";
            break;
        case 1:
            cout << "MEDIUM";
            break;
        case 2:
            cout << "MEDIUM";
            break;
        case 3:
            cout << "PREMIUM";
            break;
        case 4:
            cout << "PREMIUM";
            break;
        case 5:
            cout << "PREMIUM";
            break;
        default:
            cout << "LUXURY";
            break;
    }

    return 0;
}