#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    string s;
    // Критерій: оператори виведення та введення даних - зчитування кількості подач та рядка результатів
    cin >> n >> s;

    int setsK = 0, setsV = 0;
    int ptsK = 0, ptsV = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == 'K') {
            ptsK++;
        } else if (s[i] == 'V') {
            ptsV++;
        }

        if (ptsK >= 11 && ptsK - ptsV >= 2) {
            setsK++;
            ptsK = 0;
            ptsV = 0;
        } else if (ptsV >= 11 && ptsV - ptsK >= 2) {
            setsV++;
            ptsK = 0;
            ptsV = 0;
        }
    }

    cout << setsK << ":" << setsV << endl;
    if (ptsK > 0 || ptsV > 0) {
        cout << ptsK << ":" << ptsV << endl;
    }

    return 0;
}
