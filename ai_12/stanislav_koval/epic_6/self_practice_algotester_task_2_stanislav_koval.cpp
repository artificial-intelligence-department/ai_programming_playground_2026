//Замовлення від землевпорядника

#include <iostream>
#include <iomanip>
using namespace std;

struct Point {
    long long x, y;
};

struct Line {
    long long a, b, c; 
};

Line makeLine(Point p, Point q) {
    long long a = q.y - p.y;
    long long b = p.x - q.x;
    return {a, b, a * p.x + b * p.y};
}

Point reflect(Point p, Point c) {
    return {2 * c.x - p.x, 2 * c.y - p.y};
}

int main() {
    Point a1, a2, b1, b2, c;

    cin >> a1.x >> a1.y >> a2.x >> a2.y;
    cin >> b1.x >> b1.y >> b2.x >> b2.y;
    cin >> c.x >> c.y;

    Line first = makeLine(a1, a2);
    Line second = makeLine(reflect(b1, c), reflect(b2, c));

    // Крамера.
    long long det = first.a * second.b - first.b * second.a;
    long long detX = first.c * second.b - first.b * second.c;
    long long detY = first.a * second.c - first.c * second.a;

    if (det == 0) {
        if (detX == 0 && detY == 0) {
            cout << "Infinite solutions\n";
        } else {
            cout << "No solutions\n";
        }
        return 0;
    }

    double ax = static_cast<double>(detX) / det;
    double ay = static_cast<double>(detY) / det;
    double bx = 2 * c.x - ax;
    double by = 2 * c.y - ay;

    cout << fixed << setprecision(10);
    cout << ax << ' ' << ay << '\n';
    cout << bx << ' ' << by << '\n';

    return 0;
}