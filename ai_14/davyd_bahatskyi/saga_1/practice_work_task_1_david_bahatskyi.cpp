/*
 * Завдання 1, Варіант 6
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <cmath>
#include <iostream>
using namespace std;

int main() {
  // дійсна змінна
  float a = 1.5;
  // дійсний з подвійною точністю змінна
  double b = 15.5, x = -2.9;

  // математичні операції та математичні функції
  double y = pow(cos(pow(x, 3)), 2) - x / sqrt(a * a + b * b);
  double P = sqrt(x * x + b) - (b * b * pow(sin(x + a), 3)) / (x * y);

  cout << "y = " << y << endl;
  cout << "P = " << P << endl;

  return 0;
}
