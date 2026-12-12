// Розрахункова робота SAGA 1. Завдання 1, варіант 2: лінійний алгоритм обчислення виразів a та b
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const double PI = 3.14159265358979;

// Критерій «параметри та аргументи функції»: z передається як параметр, щоб ту саму формулу b можна було обчислити для будь-якого z
double computeB(double z)
{
    return 1.0 + z * z / (3.0 + z * z / 5.0);
}

double computeA(double x, double y, double b)
{
    // Критерій «математичні операції та функції»: cos(), sin() і pow() з <cmath> потрібні для обчислення тригонометричного виразу a
    return 2.0 * cos(x - PI / 6.0) * b / (0.5 + pow(sin(y), 2));
}

int main()
{
    // Критерій «дійсна змінна подвійної точності»: double зберігає вхідні дані та результати з достатньою точністю для тригонометрії
    double x = 1.45, y = -1.22, z = 3.5;

    cout << "Обчислення виразів a та b (варіант 2).\n";
    cout << "Вхідні дані: x = " << x << "; y = " << y << "; z = " << z << "\n";

    double b = computeB(z);
    double a = computeA(x, y, b);

    cout << fixed << setprecision(4);
    cout << "b = " << b << "\n";
    cout << "a = " << a << "\n";

    return 0;
}
