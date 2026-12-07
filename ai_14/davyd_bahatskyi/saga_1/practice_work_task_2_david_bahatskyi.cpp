/*
 * Завдання 2, Варіант 18
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <cmath>
#include <iostream>
using namespace std;

int main() {
  // цілочисельна константа
  const int N = 10;
  // одновимірний масив
  double arr[N];
  // цілочисельна змінна
  int k = 0;

  // for цикл
  for (double x = -2.5; x <= 3.0; x += 0.5) {
    // умовні оператори та розгалуження
    if (x > 2.0) {
      // оператори break і continue
      break;
    }
    if (x == -2.0) {
      cout << "x = " << x << "\ty = не існує" << endl;
      continue;
    }

    double z = abs(x) + x * x;
    double y = z * sin(pow(2 + x, 2)) / (2 + x);
    arr[k] = y;
    k++;

    cout << "x = " << x << "\ty = " << y << endl;
  }

  return 0;
}
