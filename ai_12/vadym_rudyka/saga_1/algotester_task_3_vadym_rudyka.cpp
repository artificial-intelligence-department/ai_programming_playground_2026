// Вогняне дихання
#include <iostream>
#include <cmath>

using namespace std;

// своя структура, точка з координатами x і y (критерій 16)
struct Point {
    int x, y;
};
// a і b це параметри функції, а при виклику в мейні передаємо аргументи (критерій 13)
double dist(const Point& a, const Point& b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int main(){
    Point center;
    cin >> center.x >> center.y;
    int n, k;
    cin >> n >> k;

    Point *p = new Point[n];
    double *len = new double[n];

    int i = 0;
    // while цикл щоб зчитати всі точки (критерій 9)
    while (i < n) {
        cin >> p[i].x >> p[i].y;
        len[i] = dist(center, p[i]);
        i++;
    }

    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            if (len[i] > len[j]){
                double temp = len[i];
                len[i] = len[j];
                len[j] = temp;
            }
        }
    }
    cout << len[k - 1];

    delete[] p;
    delete[] len;
    return 0;
}