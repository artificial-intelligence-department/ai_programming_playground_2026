#include <iostream>

using namespace std;

int main() {
    long long max, min;
    int n;
    cin >> n;
    
    cin >> max;
    min = max;
    for (int i = 0; i < n - 1; i++) {
        long long a;
        cin >> a;
        
        // Критерій 5: умовні оператори та розгалуження - знаходження максимального і мінімального числа
        if (a > max) {
            max = a;
        }
        
        if (a < min) {
            min = a;
        }
    }
    
    long long output = max - min;
    cout << output;
}