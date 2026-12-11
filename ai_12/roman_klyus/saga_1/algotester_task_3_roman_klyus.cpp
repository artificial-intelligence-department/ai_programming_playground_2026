#include <iostream>
using namespace std;

long long factorial(long long n) { // рекурсивна функція
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int main() {
    long long n, k;
    cin >> n >> k;

    long long combinations = factorial(n) / (factorial(k) * factorial(n - k));
    long long arrangements = factorial(n) / factorial(n - k);

    cout << combinations << " " << arrangements;
}