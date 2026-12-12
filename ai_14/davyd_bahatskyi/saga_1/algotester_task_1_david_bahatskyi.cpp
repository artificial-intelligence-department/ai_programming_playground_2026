/*
 * Завдання Алготестер №0231: "Львівська вежа"
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
  double r, h;
  cin >> r >> h;

  double pi = acos(-1.0);
  double s = (2.0 * pi * r * r * h) / (r + h);

  cout << fixed << setprecision(6) << s << endl;

  return 0;
}
