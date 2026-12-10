#include <iostream>
#include <cmath>

using namespace std;

//в коді використано рекурсивну функцію(для зміни ікс та ігрик)
//в коді використано параметри та аргументи функції(для передачі даних у функцію)
//в коді використано вказівники(для передачі змінної ікс у функцію)
void calcRecursive(double& x, const double& endX, const double& step, double& y) {

    if (x > endX + 0.00000001) {
        return;
    }

    cout << "x= " << x << " y= " << -2.4*x + 5*x - 3 << endl;
    x = x + step;

    calcRecursive(x, endX, step, y);

}

int main() {
    double startX = -2.0;
    double endX = 2.0;
    double step = 0.5;
    double y = 0.0;

    calcRecursive(startX, endX, step, y);
}