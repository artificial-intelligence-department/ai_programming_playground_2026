#include <iostream>
#include <cmath>
using namespace std;

const int SIZE = 1000;

struct State {
    int minimum;
    int count;
};

int a[SIZE][SIZE];

int rowMin[SIZE];

int findMin(const int *arr, int left, int right) {
    if (left == right) return arr[left];

    int mid = (left + right) / 2;
    return (int)fmin(findMin(arr, left, mid),
                     findMin(arr, mid + 1, right));
}

void check(State *s, int x) {
    if (x <= s->minimum) {
        s->minimum = x;
        s->count++;
    }
}

int main() {
    int n;

    do {
        if (!(cin >> n)) return 0;
    } while (n < 1 || n > SIZE * SIZE);

    for (int i = 0; i < n; i++) {
        cin >> a[i / SIZE][i % SIZE];
    }

    State state = {1000000001, 0};

    int row = 0;
    int done = 0;

    while (done < n) {
        int len = n - done;
        if (len > SIZE) len = SIZE;

        rowMin[row] = findMin(a[row], 0, len - 1);
        done += len;

        // 11. Оператор continue пропускає блок без вигуків, а break зупиняє цикл, коли числа в блоці закінчилися
        if (rowMin[row] > state.minimum) {
            row++;
            continue;
        }

        for (int j = 0; j < SIZE; j++) {
            if (j == len) break;
            check(&state, a[row][j]);
        }
        row++;
    }

    cout << state.count << endl;

    double percent = 100.0 * state.count / n;

    float root = sqrt((float)state.count);

    cerr << "Percent: " << percent << endl;
    cerr << "Square root: " << root << endl;

    return 0;
}