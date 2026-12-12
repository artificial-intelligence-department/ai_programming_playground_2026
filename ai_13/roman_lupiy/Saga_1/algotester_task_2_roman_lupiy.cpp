#include <iostream>
#include <vector>
using namespace std;

// Критерій 16: своя структура даних, вершина маршруту з координатами x та y
struct Point {
    int x;
    int y;
};

// Критерій 17: вказівники, три вершини передаються за адресами для векторного добутку
long long cross(const Point* a, const Point* b, const Point* c) {
    return (long long)(b->x - a->x) * (c->y - b->y) - (long long)(b->y - a->y) * (c->x - b->x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i].x >> p[i].y;
    }

    int left = 0, right = 0;
    for (int i = 0; i + 2 < n; i++) {
        long long cr = cross(&p[i], &p[i + 1], &p[i + 2]);
        if (cr > 0) left++;
        else if (cr < 0) right++;
    }
    cout << left << " " << right << endl;
    return 0;
}
