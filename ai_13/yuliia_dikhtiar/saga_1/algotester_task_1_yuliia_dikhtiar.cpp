#include <iostream>

using namespace std;

// Одновимірний масив — для зберігання послідовності з n цілих чисел
int a[100005];

int main() {
    int n = 0;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int currentLen = 1;
    int maxLen = 1;

    for (int i = 1; i < n; i++) {
        if (a[i] > a[i - 1]) {
            currentLen++;
            if (currentLen > maxLen) {
                maxLen = currentLen;
            }
        } else {
            currentLen = 1;
        }
    }

    cout << maxLen << endl;

    return 0;
}
