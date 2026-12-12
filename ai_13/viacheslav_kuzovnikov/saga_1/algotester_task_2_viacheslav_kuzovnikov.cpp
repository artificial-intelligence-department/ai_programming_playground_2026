/*
Класична сума зі знаменником в квадраті
Кузовніков В'ячеслав
Ші- 13
*/

#include <iostream>
#include <cmath>

using namespace std;

int main() {

    const long long MOD = 1000000007;

    long long n;

    if (!(cin >> n)) {
        return 0;
    }

    // Математична функція cbrt() 
    double cube_root = cbrt((double)n);
    long long limit = (long long)cube_root;

    long long total_sum = 0;
    long long current_i = 1;


    for (long long i = 1; i <= limit + 1; ++i) {
        
        if (i * i > n) {
            break;
        }
        total_sum = (total_sum + (n / (i * i))) % MOD;
        current_i = i + 1;
    }


    long long v = n / (current_i * current_i);


    while (v >= 1) {
        long long R = (long long)sqrt((double)(n / v));
        long long L = (long long)sqrt((double)(n / (v + 1))) + 1;

        if (L < current_i) {
            L = current_i;
        }

        if (R >= L) {
            long long count = (R - L + 1) % MOD;
            total_sum = (total_sum + (count * (v % MOD))) % MOD;
        }
        v--;
    }

    cout << total_sum << endl;

    return 0;
}