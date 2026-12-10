// Варіант 1
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
  long double a = 0.75l;
  long double b = 1.19l;
  long double c = -2.5l;
  long double x = 0.0l;
  long double hx = 0.1l;

  cout << fixed << setprecision(4);
  // 8. Цикл do while - прохід по аргументах із виконанням хоча б однієї
  // ітерації
  do {
    long double y =
        (x < 0.5l) ? (a * x + b * cos(x)) : (b * pow(x, 2) + c * sin(2 * x));
    cout << "x = " << setw(6) << x << " | y = " << y << endl;
    x += hx;
  } while (x <= 2.00001l);

  return 0;
}
