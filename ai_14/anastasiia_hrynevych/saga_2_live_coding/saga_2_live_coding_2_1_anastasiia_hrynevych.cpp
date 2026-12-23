#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    long long article = 0;
    while (!(cin >> hex >> article)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Некоректний ввід, спробуйте ще раз!";
    }
    cin.ignore(10000, '\n');
    const long long shelf = (article >> 24) & 0xFF;
    const long long quantity = (article >> 16) & 0xFF;
    const long long price_kop = (article) & 0xFFFF;
    const long long total_kop = static_cast<long long>(quantity) * static_cast<long long>(price_kop);
    const long long price_uah = price_kop/100;
    const long long price_rem = price_kop%100;
    const long long total_uah = total_kop/100;
    const long long total_rem = total_kop%100;

    cout << shelf << " " << quantity << "\n" << price_uah << "." << setw(2) << setfill('0') << price_rem << "\n" << total_uah << '.' << setw(2) << setfill('0') << total_rem << "\n";

    int category_code = 0;
    if (price_kop < 10000) {category_code = 1;}
    else if (price_kop < 29900) {category_code = 2;}
    else if (price_kop < 59900) {category_code = 3;}
    else if (price_kop > 60000) {category_code = 4;}
    switch(category_code) {
        case 1: cout << "CHEAP\n"; break;
        case 2: cout << "MEDIUM\n"; break;
        case 3: cout << "PREMIUM\n"; break;
        case 4: cout << "LUXURY\n"; break;
    } 

    return 0;
}