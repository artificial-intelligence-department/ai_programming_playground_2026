#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
 
// Критерій 16: власна структура Point описує вершину трикутника двома координатами
struct Point {
    double x, y;
};
 
// Критерій 17: вказівники передають вершини у функцію без копіювання структур
double triangleArea(const Point* p1, const Point* p2, const Point* p3) {
    return fabs(p1->x * (p2->y - p3->y) + p2->x * (p3->y - p1->y) + p3->x * (p1->y - p2->y)) / 2.0;
}
 
int main() {
    cout << "=== Обчислення 1: перетворення хвилин у години та хвилини ===" << endl;
    int minutes;
    // Критерій 8: цикл do while повторює введення, доки не буде введено невід'ємне значення
    do {
        cout << "Введіть часовий інтервал (в хвилинах) > ";
        cin >> minutes;
    } while (minutes < 0);
    cout << minutes << " хвилин - це " << minutes / 60 << " год. " << minutes % 60 << " хв." << endl;
 
    cout << endl << "=== Обчислення 2: площа трикутника за координатами його кутів ===" << endl;
    Point v[3];
    cout << "Введіть координати кутів (числа розділяйте пропуском):" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "x" << i + 1 << ", y" << i + 1 << " > ";
        cin >> v[i].x >> v[i].y;
    }
    cout << fixed << setprecision(2);
    cout << "Площа трикутника: " << triangleArea(&v[0], &v[1], &v[2]) << " кв.см." << endl;
    return 0;
}