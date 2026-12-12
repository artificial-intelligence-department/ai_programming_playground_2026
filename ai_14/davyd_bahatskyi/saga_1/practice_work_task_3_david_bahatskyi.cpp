/*
 * Завдання 3, Варіант 21
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <iostream>
using namespace std;

// своя структура даних
struct Bank {
  double sum;
  int years;
};

// параметри та аргументи функції
double resist(double r1, double r2) { return r1 + r2; }

// рекурсивна функція
double income(double s, int n) {
  if (n == 0) {
    return s;
  }
  return income(s * 1.03, n - 1);
}

int main() {
  cout << "--- Задача 1: Опір послідовного з'єднання ---" << '\n';
  double r1, r2;
  // оператори виведення та введення даних
  cout << "Введіть перший опір (Ом): ";
  cin >> r1;
  cout << "Введіть другий опір (Ом): ";
  cin >> r2;
  cout << "Опір ланцюга: " << resist(r1, r2) << " Ом" << "\n\n";

  cout << "--- Задача 2: Внесок у банку Альфа-Омега ---" << '\n';
  Bank b;
  b.years = 2;
  // do while цикл
  do {
    cout << "Введіть суму внеску (грн): ";
    cin >> b.sum;
  } while (b.sum <= 0);

  cout << "Сума через 2 роки: " << income(b.sum, b.years) << " грн" << '\n';

  return 0;
}
