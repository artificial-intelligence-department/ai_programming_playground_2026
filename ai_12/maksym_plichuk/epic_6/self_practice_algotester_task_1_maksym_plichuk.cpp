#include <iostream>

using namespace std;

struct Battery {
    long long left;
    long long right;
};

struct LiftZone {
    long long left;
    long long right;

    bool touches(Battery b) {
        return b.left <= right && b.right >= left;
    }

    void expand(Battery b) {
        if (b.left < left) left = b.left;
        if (b.right > right) right = b.right;
    }
};

Battery batteries[100000];

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        batteries[i].left = x;
        batteries[i].right = x + 1;
    }

    long long p;
    cin >> p;

    LiftZone zone = {p, p};
    int lifted_count = 0;

    for (int i = 0; i < n; ++i) {
        if (zone.touches(batteries[i])) {
            lifted_count++;
            zone.expand(batteries[i]);
        }
    }

    cout << lifted_count << endl;
    return 0;
}