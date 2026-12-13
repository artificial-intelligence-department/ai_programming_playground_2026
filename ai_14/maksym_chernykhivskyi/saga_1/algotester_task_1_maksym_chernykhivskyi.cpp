#include <iostream>

using namespace std;

void swap (long long &a, long long &b) {
    long long temp = a;
    a = b;
    b = temp;
}

long long getNSD(long long a, long long b) {
    while (b > 0) {
        a %= b;
        swap(a, b); 
    }
    return a;
}

int main() {
    // Критерій 1: цілочисельна змінна - число, кількість партій
    int n;
    cin >> n;
    long long output = 0;
    long long NSD = 0;
    long long *arr = new long long[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        NSD = getNSD(NSD, arr[i]);
    }
    
    for (int i = 0; i < n; i++) {
        output += arr[i] / NSD;
    }
    cout << output;
    
    delete[] arr;
    return 0;
}