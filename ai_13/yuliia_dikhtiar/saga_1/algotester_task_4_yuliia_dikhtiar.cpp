#include <iostream>

using namespace std;

// Своя структура даних — описує точку з координатами (x, y) тюльпана на площині
struct Point {
    int x;
    int y;
};

Point points[100005];

// Вказівники — передача адреси структури через вказівник const Point* для обчислення квадрата відстані без копіювання
int distanceSquared(const Point* p) {
    return p->x * p->x + p->y * p->y;
}

int main() {
    int n = 0;
    cin >> n;

    for (Point* ptr = points; ptr < points + n; ptr++) {
        cin >> ptr->x >> ptr->y;
    }

    int minDist = distanceSquared(&points[0]);
    int count = 0;

    for (Point* ptr = points; ptr < points + n; ptr++) {
        int d = distanceSquared(ptr);
        if (d < minDist) {
            minDist = d;
            count = 1;
        } else if (d == minDist) {
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
