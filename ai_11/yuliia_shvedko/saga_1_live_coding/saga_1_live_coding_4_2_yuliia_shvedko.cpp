#include <iostream>
using namespace std;

int main() {
    int n, b;
    cin >> n >> b;
    if(cin.fail() || n < 1 || b < 1) {
        cout << "Введено некоректні дані." << endl;
        return 0;
    }
    int *arr = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        if(cin.fail() || arr[i] < 1) {
        cout << "Введено некоректні дані." << endl;
        return 0;
    }
    }
    int max = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if(i != j) {
                if((arr[i] + arr[j]) > max && (arr[i] + arr[j]) <= b)
                max = (arr[i] + arr[j]);
            }
        }
    }
    int c = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if(i != j && (arr[i] + arr[j]) == max) {
                c++;
            }
        }
    }
    if(c == 0 || max == 0) {
        cout << "NO" << endl;
        return 0;
    }
    cout << max << endl;
    cout << c/2 << endl;
}