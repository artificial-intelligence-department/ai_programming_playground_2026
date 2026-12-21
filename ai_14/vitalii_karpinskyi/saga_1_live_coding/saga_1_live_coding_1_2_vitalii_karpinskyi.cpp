#include <iostream>

using namespace std;

int main() {
    int n, s;

    cin >> n; 
    if (cin.fail() || n < 1 || n > 20) {
        return 0;
    }

    cin >> s; 
    if (cin.fail() || s < 0 || s > 2000) {
        return 0;
    }

    int *prices = new int[n];

    for (int i = 0; i < n; i++) {
        cin >> prices[i];
        if (cin.fail() || prices[i] < 1 || prices[i] > 500) {
        return 0;
        }
    }
    for (int i = 0; i < n; i++) {
        cout << prices[i] << " ";

    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (prices[j] > prices[j + 1]) {
                int temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << prices[i] << " ";

    }

    unsigned long long count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1; j++) {
            int sum = prices[i];
            if (sum + prices[j] <= s) {
                count++;
                sum += prices[j];
            } 
            
        }
    }

    cout << count;



    return 0;



}