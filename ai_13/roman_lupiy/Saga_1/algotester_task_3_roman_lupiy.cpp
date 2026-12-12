#include <iostream>
using namespace std;

int main() {
    long long lo = 1, hi = 1000000000;

    // Критерій 11: оператори break і continue, break завершує пошук при "=", continue переходить до наступного запиту
    for (int q = 0; q < 47; q++) {
        long long mid = (lo + hi) / 2;
        cout << mid << endl;
        char ans;
        cin >> ans;
        if (ans == '=') break;
        if (ans == '<') {
            lo = mid + 1;
            continue;
        }
        hi = mid - 1;
    }
    return 0;
}
