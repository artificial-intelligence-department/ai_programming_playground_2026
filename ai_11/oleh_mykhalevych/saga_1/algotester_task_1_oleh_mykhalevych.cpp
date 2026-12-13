#include <iostream>

using namespace std;

int main() {
    // Критерій: цілочисельна змінна - збереження кількості зубів n, порогу k та довжин відрізків
    int n, k;
    cin >> n >> k;

    int currentLen = 0;
    int maxLen = 0;

    for (int i = 0; i < n; i++) {
        int sharpness;
        cin >> sharpness;
        if (sharpness >= k) {
            currentLen++;
            if (currentLen > maxLen) {
                maxLen = currentLen;
            }
        } else {
            currentLen = 0;
        }
    }

    cout << maxLen << endl;
    return 0;
}
