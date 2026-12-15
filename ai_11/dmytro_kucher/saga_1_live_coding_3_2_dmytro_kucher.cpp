#include <iostream>
using namespace std;

int gcd (long long a, long long b) {
    
    


}

int main () {

    int n;

    if (!(cin >> n) || n < 1 || n>100) {
        cout << "Помилка!\n";
        return 1;
    }

    long long a[100];

    for (int i = 0; i<n; i++) {
        if (!(cin >> a[i]) || a[i] < 0) {
            cout << "Помилка!\n";
            return 1;
        }
    }

    for (int i = 0; i<n-1; i++) {
        gcd(a[i], a[i+1]);
    }







    return 0;
}