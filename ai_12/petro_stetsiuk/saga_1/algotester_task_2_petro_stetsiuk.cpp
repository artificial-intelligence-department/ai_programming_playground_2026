/* 
Petro Stetsiuk 
AI-12 
Task - Вітряк
*/
#include <iostream>
using namespace std;

// Своя структура даних: точка на площині
struct Point {
    int x, y;
};

// Квадрат відстані між точками (передаються через вказівники)
int dist(Point* a, Point* b) {
    int dx = a->x - b->x;
    int dy = a->y - b->y;
    return dx * dx + dy * dy;
}

int main() {
    Point z, c, p;      // z - Зеник, c - центр вітряка, p - вершина
    int n, r = 0;       // r - найбільший квадрат відстані від центра

    cin >> z.x >> z.y >> c.x >> c.y >> n;

    // Шукаємо найдальшу від центра вершину
    for (int i = 0; i < n; i++) {
        cin >> p.x >> p.y;
        int d = dist(&c, &p);
        if (d > r) r = d;
    }

    // Зеника зіб'є, якщо він у межах круга, який описує вітряк
    if (dist(&c, &z) <= r) cout << "YES" << endl;
    else cout << "NO" << endl;
}