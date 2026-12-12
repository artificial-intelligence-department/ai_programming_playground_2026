/*
 * Завдання 4, Варіант 2
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <iostream>
using namespace std;

int main() {
  // двовимірний масив
  double tab[17][2];
  double x = -4.0;
  int i = 0;

  // while цикл
  while (x <= 4.0) {
    tab[i][0] = x;
    tab[i][1] = 2 * x * x - 5 * x - 8;
    x += 0.5;
    i++;
  }

  cout << "x\ty" << endl;
  // вказівники
  double *p = &tab[0][0];
  for (int j = 0; j < i; j++) {
    cout << *(p + j * 2) << "\t" << *(p + j * 2 + 1) << endl;
  }

  return 0;
}
