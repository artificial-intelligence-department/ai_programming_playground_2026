#include <iostream>
using namespace std;

int main() {
    int n;
    int b;
    cin >> n >> b;
    if(n < 0 || cin.fail()) {
        cout << "Введено некоректні дані." << endl;
        return 0;
    }
    if(b < 2 || b > 16 || cin.fail()) {
        cout << "Введено некоректні дані." << endl;
        return 0;
    }
    if(n == 0)
    cout << "0" << endl << "1" << endl << "YES" << endl;
    else {
    int arr[100000];
    int m = 0;
    while(n > 0) {
        arr[m] = n % b;
        n = n / b;
        m++;
    }
    char arr2[100000];
    for (int i = 0; i < m; i++) {
        if(arr[i] <= 9) {
            arr2[i] = arr[i] + '0';
        }
        else if(arr[i] > 9) {
            arr2[i] = arr[i] + 'A' - 10;
        }
    }
    for (int i = m - 1; i >= 0; i--) {
        cout << arr2[i];
    }
    cout << endl;
    cout << m << endl;
    bool q = true;
    for(int i = 0; i < m; i++) {
        if(arr[i] != arr[m - i - 1])
        q = false;
    }
    if(q)
    cout << "YES" << endl;
    else
    cout << "NO" << endl;
    }
    return 0;
}