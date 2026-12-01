#include <iostream>

using namespace std;

struct Battery {
    int left;  // стовпець, де лежить ліва половина
    int right; // стовпець, де лежить права половина
};

Battery* createBatteries(int n) {
    Battery* batteries = new Battery[n];
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        batteries[i].left = x;
        batteries[i].right = x + 1;
    }
    return batteries;
}

bool touchesLifted(const Battery& b, bool* lifted) {
    return lifted[b.left] || lifted[b.right];
}

void lift(const Battery& b, bool* lifted) {
    lifted[b.left] = true;
    lifted[b.right] = true;
}

int main() {

    int n, p;
    cin >> n;

    Battery* batteries = createBatteries(n);
    cin >> p;

    bool* lifted = new bool[100002]; // стовпці, які піднімаються разом з платформою
    for (int i = 0; i < 100002; i++) {
        lifted[i] = false;
    }
    lifted[p] = true;

    int count = 0;
    for (int i = 0; i < n; i++) { // пізніша батарейка лежить вище за ранішу
        if (touchesLifted(batteries[i], lifted)) {
            lift(batteries[i], lifted);
            count++;
        }
    }

    cout << count << endl;

    delete[] batteries;
    delete[] lifted;

    return 0;
}