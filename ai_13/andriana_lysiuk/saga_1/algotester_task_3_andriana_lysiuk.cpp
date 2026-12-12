#include <iostream>

using namespace std;

//вимога 12: рекурсивна функція для підрахунку кількості нулів у кінці n! за формулою Лежандра
long long countTrailingZeros(long long n) {
    if (n < 5) {
        return 0;
    }
    return n / 5 + countTrailingZeros(n / 5);
}

int main() {
    long long n;
    cin >> n;

    cout << countTrailingZeros(n) << endl;

    return 0;
}