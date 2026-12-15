#include <iostream>

using namespace std;

int main() {
    int n;
    while (!(cin>>n)) {
        cin.clear();
        cin.ignore(10000, '\n');
    }
    if (n < 1 || n > 5000) {
        cout << "Invalid input\n";
        return 0;
    }

    int* arr = new int[n];

    int totalSum = 0;
    int discount = 0;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    int a, b, c;
    int min;
    for (int i = 0; i < n; i++) {
        if ((i+1) % 3 == 1) {
            a = arr[i];
            min = a;
        }
        else if ((i+1) % 3 == 2) {
            b = arr[i];
            if (b < min) min = b;
        }
        else if ((i+1) % 3 == 0) {
            c = arr[i];
            if (c < min) min = c;
            if (min > 10000) min = 10000;
            totalSum += (a+b+c)-min;
            discount += min;
            a = b = c = 0;
        }
        if (i > n-2) {
            totalSum += a+b+c;
        }
    }

    cout << totalSum << endl;
    cout << discount << endl;

    delete[] arr;
    return 0;
}