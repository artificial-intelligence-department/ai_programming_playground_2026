#include <iostream>
using namespace std;

int main() {
    // Константа задає максимальну кількість акумуляторів.
    const int maxBatteries = 100000;

    int n;
    cin >> n;

    // Одновимірний масив зберігає ліву позицію кожного акумулятора.
    int positions[maxBatteries];
    // Цикл для зчитування позицій акумуляторів.
    for (int i = 0; i < n; i++) {
        cin >> positions[i];
    }

    int p;
    cin >> p;

    bool lifted[100002] = {};
    lifted[p] = true;

    int answer = 0;

    for (int i = 0; i < n; i++) {
        int x = positions[i];

        if (lifted[x] || lifted[x + 1]) {
            answer++;
            lifted[x] = true;
            lifted[x + 1] = true;
        }
    }

    cout << answer << '\n';
    return 0;
}