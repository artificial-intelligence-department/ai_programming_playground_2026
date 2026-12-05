#include <iostream>
using namespace std;

struct Point { // власна структура даних
    long long x;
    long long y;
};

Point flowers[100000];

long long squared_distance(Point *point) {
    return point->x * point->x + point->y * point->y;
}

int main() {
    int n;
    cin >> n;

    for (int i {0}; i < n; i++) {
        cin >> flowers[i].x >> flowers[i].y;
    }

    Point *nearest = &flowers[0]; // вказівник

    for (int i {1}; i < n; i++) {
        if (squared_distance(&flowers[i]) < squared_distance(nearest)) nearest = &flowers[i];
    }

    int count {0};
    long long min_distance = squared_distance(nearest);

    for (int i {0}; i < n; i++) {
        if (squared_distance(&flowers[i]) == min_distance) count = count + 1;
    }

    cout << count;
}