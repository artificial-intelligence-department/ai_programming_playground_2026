#include <iostream>

using namespace std;

int main() {
    long long sum;
    int age, day;
    bool card;

    if (!(cin >> sum >> age >> card >> day)) {
        cout << "error" << endl;
        return 1;
    }
    if (day < 1 || day > 7 || sum > 1000000 || sum < 0 || age < 0 || age > 120) {
        cout << "error" << endl;
        return 1;
    }
    int sale = 0;
    if (age <= 12 || age >= 60) {
        sale += 10;
    }
    switch (day) {
        case 6:
            sale += 5;
            break;
        case 7:
            sale += 5;
            break;
    }
    if (card) {
        sale += 3;
    }
    if (sum >= 100000) {
        sale += 2;
    }

    if (sale >15) {
        sale = 15;
    }
    long long saleSum = sum * sale / 100; 
    cout << sale << endl;
    cout << saleSum << endl;
    cout << sum - saleSum << endl; 
}