#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n, p;
    if(!(cin >> n >> p)) {
        cout << "Введіть числове значення!";
        return 1;
    }
    if(n < 1 || n > 1000) {
        cout << "n має бути в межах від 1 до 1000";
        return 1;
    }
    if(p < 0 || p > 1000000) {
        cout << "p має бути в межах від 0 до 1000000";
        return 1;
    }
    int* a = new int[n];
    for(int i =0; i<n; i++) {
        if(!(cin >> a[i])) {
            cout << "Введіть числове значення!";
            return 1;
        }
        if(a[i] < 0 || a[i] > 1000000) {
        cout << "xi має бути в межах від 0 до 1000000";
        return 1;
        }
    }
    int sum =0;
    int* index = new int[n];
    bool* is_valid = new bool[n];
    int min =a[0];
    int temp_j =0, temp_x =0;
    for(int i =0; i<n; i++) {
        for(int j =0; j<n; j++) {
            int x = p - a[j];
        if(abs(x) < min && is_valid[j] != true) {
            min = abs(x); 
            temp_x = abs(x);
            temp_j = j;
        }
    }
        p = a[temp_j];
        index[i] = temp_j+1;
        sum += temp_x;
        is_valid[temp_j] = true;
        min = 1000000;
    }
    for(int i =0; i <n; i++) {
        cout << index[i] << ' ';
    }
    cout << endl;
    cout << sum;
    delete[] a;
    a = nullptr;
    delete[] index;
    index = nullptr;
    delete[] is_valid;
    is_valid = nullptr;
    return 0;
}