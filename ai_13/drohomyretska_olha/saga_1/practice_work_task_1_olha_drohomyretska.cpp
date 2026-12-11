#include <iostream>
#include <cmath>
using namespace std;

int main () {
  double const X = 1.25;
  double const Y = 0.93;
  double const E = 2.72;
  //Критерій 14 - в коді використано математичні операції та математичні функції для обчислення значення констант Х, Y та  значення виразу p.
  double a = (1 - Y) * (pow(X + Y, 2) / pow(X + 4, 3)) / (exp(- (X-2)) + pow(X, 3) + 4);
  double b = (1 + cos(Y - 2))/(pow(X, 4/2) + pow(sin(Y - 2), 2));
  double p = a / b;
  cout << "p = " << p << endl;
  return 0;
}