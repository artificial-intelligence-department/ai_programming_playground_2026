#include <iostream>
#include <cstdio>

using namespace std;

int main() {
    double y;
    // 2. В коді використана дійсна змінна для збереження аргументу х
    float x = -2.0f;
    float dx = 0.5f;

    cout << "Таблиця значень функції y = -2,4x + 5x - 3:\n";
    cout << "+-----------+-----------+\n";
    // 8. В коді використаний do while цикл для виведення таблиці
    do {
        y = (-2.4 * x) + (5 * x) -3;

        printf("| x = %5.2f | y = %5.2f |\n", x, y);
        x += dx; 
    } while(x <= 2.0001f);
    cout << "+-----------+-----------+\n";

    return 0;
}