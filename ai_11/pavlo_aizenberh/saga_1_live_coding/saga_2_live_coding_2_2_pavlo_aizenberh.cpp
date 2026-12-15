#include <iostream>
using namespace std;

const int MAX_DISCOUNT = 10000;

long long findMinimum(int arr[], int n) {
    if (n < 3) return 0;
    int minimum = 1000001;
    long long sum = 0;
    for (int i = 0; i < n; i += 3) {
        if (arr[i] < minimum) minimum = arr[i];
        if (arr[i + 1] < minimum) minimum = arr[i + 1];
        if (arr[i + 2] < minimum) minimum = arr[i + 2];
        
        if (minimum > MAX_DISCOUNT) {
            sum += 10000;
            continue;
        }

        sum += minimum;
    }

    return sum;
}

int main() {
    int n;
    cin >> n;
    long long sum = 0;

    int* arr = new int [n];
    for (int i = 0; i < n; i++) {
        if (!cin >> arr[i]) return 1;
        sum += arr[i];
    }

    cout << sum - findMinimum(arr, n) << "\n";
    cout << findMinimum(arr, n);

    delete[] arr;
}