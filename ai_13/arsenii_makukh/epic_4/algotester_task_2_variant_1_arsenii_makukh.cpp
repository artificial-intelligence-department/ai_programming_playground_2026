/*
Назва: Algotester Lab 2 variant 1
Автор: Макух Арсеній
Група: ШІ-13
*/

#include <iostream>
using namespace std;

const int MAX = 100000;

int main() {
    int r[MAX];
    int N;

    cin >> N;

    if (N < 1 || N > MAX) {
        return 1;
    }

    for (int i = 0; i < N; i++) {
        cin >> r[i];
    }

    if (N == 1) {
        cout << 0 << endl;
        return 0;
    }

    for (int i = 0; i < N - 1; i++) {
        for (int j = i + 1; j < N; j++) {
            if (r[i] > r[j]) {
                int temp = r[i];
                r[i] = r[j];
                r[j] = temp;
            }
        }
    }

    int result1 = r[N - 1] - r[1];

    int result2 = r[N - 2] - r[0];

    if (result1 < result2) {
        cout << result1 << endl;
    } else {
        cout << result2 << endl;
    }

    return 0;
}
