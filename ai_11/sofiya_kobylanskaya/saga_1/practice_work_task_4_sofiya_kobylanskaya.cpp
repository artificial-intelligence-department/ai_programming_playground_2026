#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    // Критерій 2: використання змінної типу float для збереження дійсних чисел.
    float x = -4;

    // Критерій 9: використання циклу while для перебору значень x із заданим кроком.
    while (x <= 4)
    {
        float y = abs(x - 2) + abs(x + 1);
        cout << "x = " << x;
        cout << ", y = " << y << endl;
        x += 0.5;
    }
    return 0;
}