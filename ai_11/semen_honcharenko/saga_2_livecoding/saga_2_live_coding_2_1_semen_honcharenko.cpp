#include <iostream>
using namespace std;

int main() {
    long long serial = 0;
    int shelf = 0;
    int count = 0;
    int price = 0;

    cin >> hex >> serial;
    if (serial < 0 or serial > 4294967296 or cin.fail()) {
        cout << "Error. serial must be between 0 and 4294967296\n";
        return 0;
    }
    
    shelf = serial / 16777216;
    count = serial / 65536 % 256;
    price = serial % 65536;

    int choice = 0;
    if (price < 10000) {
        choice = 1;
    }
    else if (price < 30000) {
        choice = 2;
    }
    else if (price < 60000) {
        choice = 3;
    }
    else if (price >= 60000) {
        choice = 4;
    }

    cout << shelf << " " << count << "\n";

    if (price % 100 == 0) {
        cout << price/100 << ".00\n";
    }
    else if (price % 100 < 10) {
        cout << price/100 << ".0" << price % 1000 << "\n";
    }
    else {
        cout << price/100 << "." << price % 100 << "\n";
    }

    int total_price = count*price;
    if (total_price % 100 == 0) {
        cout << total_price/100 << ".00\n";
    }
    else if (total_price % 100 < 10) {
        cout << total_price/100 << ".0" << total_price % 1000 << "\n";
    }
    else {
        cout << total_price/100 << "." << total_price % 100 << "\n";
    }

    switch (choice) {
        case 1:
            cout << "CHEAP\n";
            break;
        case 2:
            cout << "MEDIUM\n";
            break;
        case 3:
            cout << "PREMIUM\n";
            break;
        case 4:
            cout << "LUXURY\n";
            break;
    }
    return 0;
}