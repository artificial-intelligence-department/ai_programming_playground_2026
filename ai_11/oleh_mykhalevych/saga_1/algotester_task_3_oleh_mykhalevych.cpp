#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int k, n;
    cin >> k >> n;

    int prices[100];
    for (int i = 0; i < n; i++) {
        cin >> prices[i];
    }

    sort(prices, prices + n);

    int count = 0;
    // Критерій: for цикл - послідовний перебір відсортованих цін атракціонів у межах бюджету k
    for (int i = 0; i < n; i++) {
        if (k >= prices[i]) {
            k -= prices[i];
            count++;
        } else {
            break;
        }
    }

    cout << count << endl;
    return 0;
}
