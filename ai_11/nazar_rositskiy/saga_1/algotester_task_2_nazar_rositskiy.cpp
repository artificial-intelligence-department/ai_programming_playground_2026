//Красива матриця
#include <iostream>

using namespace std;


int main() {
    int n;
    cin >> n;

    //в коді використаний двовимірний масив(для зберігання матриці) 
    int beautiful[n][n];

    int currentVal = 1;
    for (int diff = n - 1; diff >= -(n - 1); diff--) {
        for (int i = 0; i < n; i++) {
            int j = i - diff;
            //в коді використано оператори break і continue(для обчислення)
            if (j < 0) {
                continue;
            }
            if (j >= n) {
                break;
            }
            beautiful[i][j] = currentVal++;
        }
    }

    int changes = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val;
            cin >> val;
            if (val == beautiful[i][j]) {
                continue;
            }
            changes++;
        }
    }
    cout << changes << endl;
}