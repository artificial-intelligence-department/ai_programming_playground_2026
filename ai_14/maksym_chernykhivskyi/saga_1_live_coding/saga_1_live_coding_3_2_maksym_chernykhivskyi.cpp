#include <iostream>

using namespace std;

int getGCD(int a, int b) {
    int temp = b;
    b = a % b;
    a = temp;
    if (b == 0) return a;

    return getGCD(a, b);
}

// int arrGCD(int arr[], int n) {
//     int gcd = 0;
//     static int i = 0;
//     gcd = getGCD(gcd, arr[i]);
//     if (i = n - 1) {
//         return getGCD(arr[i], arr[i+1]);
//     }
//     return arrGCD(*arr + i, n-i-1);
// }

int main() {
    int n;
    if (!(cin >> n || n < 1 || n > 100)) return 0;
    
    int *arr = new int[n];
    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i] || arr[i] < 1 || arr[i] > 100)) return 0;
    }

    // Рекурсивною функцією не вийшло
    int gcd = 0;
    for (int i = 0; i < n; i++) {
        gcd = getGCD(gcd, arr[i]);
    }

    cout << gcd << endl;
    int *set = new int[n];
    int set_sum = 0;
    for (int i = 0; i < n; i++) {
        set[i] = arr[i] / gcd;
        cout << set[i] << " ";
        set_sum += set[i];
    }
    cout << endl;
    
    cout << set_sum;
    


    delete[] set;
    delete[] arr;
}