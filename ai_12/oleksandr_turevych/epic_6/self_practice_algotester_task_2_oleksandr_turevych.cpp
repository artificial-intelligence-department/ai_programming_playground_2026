/*
 * Епік 6 - Self Practice 2 (Algotester: Гори акумуляторів)
 * Моделювання підняття акумуляторів платформою за O(n) з використанням структур (без STL).
 *
 * Автор: Туревич Олександр
 * Група: ШІ-12
 */

#include <iostream>

using namespace std;

const int MAX_COORD = 100005;

struct Battery {
    int leftCol;
    int rightCol;
};

struct Warehouse {
    bool* liftedCol;
    int liftedCount;
};

void initWarehouse(Warehouse& wh, int platform) {
    wh.liftedCol = new bool[MAX_COORD];
    for (int i = 0; i < MAX_COORD; i++) {
        wh.liftedCol[i] = false;
    }
    wh.liftedCol[platform] = true;
    wh.liftedCount = 0;
}

void processBattery(Warehouse& wh, const Battery& b) {
    if (wh.liftedCol[b.leftCol] || wh.liftedCol[b.rightCol]) {
        wh.liftedCol[b.leftCol] = true;
        wh.liftedCol[b.rightCol] = true;
        wh.liftedCount++;
    }
}

void destroyWarehouse(Warehouse& wh) {
    delete[] wh.liftedCol;
    wh.liftedCol = nullptr;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    Battery* batteries = new Battery[n];
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        batteries[i].leftCol = x;
        batteries[i].rightCol = x + 1;
    }

    int p;
    cin >> p;

    Warehouse wh;
    initWarehouse(wh, p);

    for (int i = 0; i < n; i++) {
        processBattery(wh, batteries[i]);
    }

    cout << wh.liftedCount << "\n";

    destroyWarehouse(wh);
    delete[] batteries;

    return 0;
}
