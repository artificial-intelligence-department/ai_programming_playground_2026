#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n;
    cin >> n;

    int k = sqrt(n);

    //Критерій 7: двовимірний масив зберігає повідомлення у квадратній таблиці
    char table[10][10];

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            cin >> table[i][j];
        }
    }

    for (int d = 0; d <= 2 * k - 2; d++) {
        for (int i = 0; i < k; i++) {
            int j = d - i;

            //Критерій 11: continue пропускає стовпці за правою межею, а break завершує діагональ при від'ємному j
            if (j >= k) {
                continue;
            }

            if (j < 0) {
                break;
            }

            cout << table[i][j];
        }
    }

    cout << endl;

    return 0;
}