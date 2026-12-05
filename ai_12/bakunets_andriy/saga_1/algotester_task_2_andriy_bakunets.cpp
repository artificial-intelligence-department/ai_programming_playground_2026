#include <cstdio>

using namespace std;

long long nsd (long long b, long long y) {     // Критерій 12 - в коді використано рекурсивну функцію , щоб порахувати НСД
    if (y == 0) {
        return b;
    }
    return nsd(y, b % y);
}

int main() {

    long long n = 0;

    long long b = 0;

    long long y = 0;

    scanf("%lld %lld %lld", &n, &b, &y);   // Критерій 15 - в коді використано оператори виведення та введення даних (нижче ще прінф, якщо cin , cout - то вони всюди), для виводу

    long long meja = n - 1;

    long long nsk = b / nsd(b, y) * y;

    long long answer = meja / b + meja / y - meja / nsk;

    printf("%lld\n", answer);

    return 0;
}
