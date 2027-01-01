#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

int main() {
    string symbs = "0123456789ABCDEF";
    string input;

    int priceClass, shelve, amount;

    double decPrice = 0.0, price = 0.0;

    cout << "input: ";
    cin >> input;
    if (input.length() != 8) {
        cout << "111" << endl;
        return 1;
    }

    shelve = (input[0] - '0') + (input[1] - '0');
    amount = (input[2] - '0') + (input(3) - '0');
    decPrice = (input[4] - '0') + (input[5] - '0') + (input[6] - '0') + (input[7] - '0');

    // if (decPrice < 1 || shelve < 1 || amount < 1) {
    //     cout << "222" << endl;
    //     return 1;
    // }

    if (decPrice < 100) {
        priceClass = 1;
    } else if (decPrice < 299 && decPrice >= 100 ) {
        priceClass = 2;
    } else if (decPrice < 599 && decPrice >= 300) {
        priceClass = 3;
    } else {
        priceClass = 4;
    }

    double totalValue = decPrice * amount;

    cout << shelve << " " << amount << endl << setprecision(2) << decPrice << endl << totalValue << endl;

    switch (priceClass){
        case 1:
            cout << "CHEAP" << endl;
            break;
        case 2:
            cout << "MEDIUM" << endl;
            break;
        case 3:
            cout << "PREMIUM" << endl;
            break;
        case 4:
            cout << "LUXURY" << endl;
            break;
        default:
            break;
    }

    return 0;
}