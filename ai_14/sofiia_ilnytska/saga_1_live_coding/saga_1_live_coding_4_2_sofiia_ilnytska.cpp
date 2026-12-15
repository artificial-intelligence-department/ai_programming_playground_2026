#include <iostream>
using namespace std;

int main() {
    int n, B;
    cin >> n >> B;

    if (cin.fail() || n < 1 || n > 2000) {
        cout << "Неправильні дані!" << endl;
        return 0;
    }
    if (cin.fail() || B < 1 || B > 2 * 1000000) {
        cout << "Неправильні дані!" << endl;
        return 0;
    }
    int array[n];
    for (int i = 0; i < n; i++) {
        cin >> array[i];
        if (cin.fail() || array[i] < 1) {
            cout << "Неправильні дані!" << endl;
            return 0;
        }
    }
    int count = 0;
    int maxPair = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1; j++) {
            if (array[i] + array[j+1] <= B) {
                if (array[i] + array[j+1] > maxPair) {
                    maxPair = array[i] + array[j+1];
                }
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n - 1; j++) {
            if (array[i] + array[j+1] == maxPair) {
                count++;
            } 
            
        }
    }
    if (count != 0) {
        cout << maxPair << endl;
        cout << count << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}