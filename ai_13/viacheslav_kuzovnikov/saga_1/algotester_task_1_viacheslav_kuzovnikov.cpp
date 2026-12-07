/*
Верховна Рада
Кузовніков В'ячеслав
Ші-13
*/

#include <iostream>

using namespace std;

// Власна функція
long long find_gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

int main (){

    // Цілочисельна змінна
    int n;
    if (!(cin >> n)) return 0;

    long long a[1005];
    long long common_gcd = 0;

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        common_gcd = find_gcd(common_gcd, a[i]);
    }

    long long total_seats = 0;
    for (int i = 0; i < n; ++i) {
        total_seats += a[i] / common_gcd;
    }

    cout << total_seats << "\n";

    return 0;

}