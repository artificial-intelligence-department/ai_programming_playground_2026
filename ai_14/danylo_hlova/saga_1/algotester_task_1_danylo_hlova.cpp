#include <iostream>
using namespace std;

const int MAX_A = 1000;

//Критерій 13: в коді використано параметри та аргументи функції
void updateMax(long long* best, long long value) {
    if (value > *best) {
        *best = value;
    }
}

int main() {
    int n;
    cin >> n;

    //Критерій 6: в коді використаний одновимірний масив
    int lastPos[MAX_A + 1] = {0};
    int index = 1;
    //Критерій 9: в коді використаний while цикл
    while (index <= n) {
        int value;
        cin >> value;
        lastPos[value] = index;
        index++;
    }

    long long best = 0;
    for (int x = 1; x <= MAX_A; x++) {
        if (lastPos[x] == 0) continue;
        for (int y = x; y <= MAX_A; y++) {
            if (lastPos[y] == 0) continue;
            long long value = 1LL * x * lastPos[y] + 1LL * y * lastPos[x];
            updateMax(&best, value);
        }
    }

    cout << best << endl;
    return 0;
}