/*
Saga 1. Програмний Код №5
Algotester, задача "Спільна точка"
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
using namespace std;

int main () {

    int x1, x2, x3, x4;
    int y1, y2, y3, y4;

    cin >> x1 >> y1 >> x2 >> y2;
    cin >> x3 >> y3 >> x4 >> y4;

    int maxX = 0, minX = 0;
    int maxY = 0, minY = 0;

    if (x1 > x3) maxX = x1;
    else maxX = x3;

    if (x2 < x4) minX = x2;
    else minX = x4;

    if (y1 > y3) maxY = y1;
    else maxY = y3;

    if (y2 < y4) minY = y2;
    else minY = y4;

    int x0 = (maxX + minX) / 2;
    int y0 = (maxY + minY) / 2;

    cout << x0 << " " << y0;

    return 0;
}