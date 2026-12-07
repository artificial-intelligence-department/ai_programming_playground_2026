#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;

// Критерій 16: власна структура даних - точка з координатами
struct Point { long long x, y; };


double triangleArea(const Point* p){  // Критерій 17: вказівник - функція отримує адресу масиву вершин
    long long cross = (p[1].x - p[0].x) * (p[2].y - p[0].y) - (p[2].x - p[0].x) * (p[1].y - p[0].y);
    return fabs((double)cross) / 2.0;
}

int main(){
   
    Point p[3];
    for (int i = 0; i < 3; i++) {
        cin >> p[i].x >> p[i].y;
    }
    int k;
    string s;
    cin >> k >> s;
    cout << fixed << setprecision(10) << triangleArea(p) / pow(2, k) << endl;
    return 0;
}