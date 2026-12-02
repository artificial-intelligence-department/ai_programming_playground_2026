//подарок на дн 0324

#include <iostream>
using namespace std;

struct Hex {
    long long x, y, z;
};

Hex operator-(const Hex& a, const Hex& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

long long absLL(long long v) { return v < 0 ? -v : v; }

Hex getCoords(long long id) {
    if (id == 0) return {0, 0, 0};

    long long l = 1, r = 1000000000LL, ring = 1;
    while (l <= r) {
        long long mid = (l + r) / 2;
        if (3 * mid * (mid + 1) >= id) {
            ring = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }

    long long rem = id - 3 * (ring - 1) * ring; // 1 .. 6*ring
    Hex cur = {ring, -ring, 0};
    const int dx[6] = {0, -1, -1, 0, 1, 1};
    const int dy[6] = {1, 1, 0, -1, -1, 0};
    const int dz[6] = {-1, 0, 1, 1, 0, -1};

    for (int dir = 0; dir < 6; dir++) {
        long long step = (rem < ring) ? rem : ring;
        cur.x += step * dx[dir];
        cur.y += step * dy[dir];
        cur.z += step * dz[dir];
        rem -= step;
        if (rem == 0) break;
    }
    return cur;
}

int main() {
    long long a, b;
    if (!(cin >> a >> b)) return 0;

    Hex d = getCoords(a) - getCoords(b);
    cout << (absLL(d.x) + absLL(d.y) + absLL(d.z)) / 2 << '\n';
    return 0;
}