// варіант 24
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

int main() {
  const long double PI = acosl(-1.0l);

  cout << "Обчислення об'єму циліндра." << endl;
  cout << "Введіть початкові дані:" << endl;

  long double radius = 0.0l;
  long double height = 0.0l;

  // 15. Оператори виведення та введення даних - веведення "інтерфайсу" та
  // зчитування радіуса циліндра
  cout << "радіус підстави (см) > ";
  // 5. Умовні оператори та розгалуження - перевірка чи радіус валідний
  if (!(cin >> radius) || radius <= 0) {
    cout << "Помилка: некоректний радіус." << endl;
    return 1;
  }

  cout << "висоту циліндра (см) > ";
  if (!(cin >> height) || height <= 0) {
    cout << "Помилка: некоректна висота." << endl;
    return 1;
  }

  long double volume =
      (PI * radius * radius * height > numeric_limits<long double>::max())
          ? numeric_limits<long_double_t>::max()
          : PI * radius * radius * height;
  cout << fixed << setprecision(2);
  cout << "Об'єм циліндра " << volume << " см. куб." << endl;

  cout << endl;
  cout << "Обчислення опору електричного ланцюга (три послідовно сполучені "
          "резистори)."
       << endl;
  cout << "Введіть опори резисторів (Ом):" << endl;

  long double r1 = 0.0l;
  long double r2 = 0.0l;
  long double r3 = 0.0l;

  cout << "R1 (Ом) > ";
  if (!(cin >> r1) || r1 < 0) {
    cout << "Помилка: некоректний опір R1." << endl;
    return 1;
  }

  cout << "R2 (Ом) > ";
  if (!(cin >> r2) || r2 < 0) {
    cout << "Помилка: некоректний опір R2." << endl;
    return 1;
  }

  cout << "R3 (Ом) > ";
  if (!(cin >> r3) || r3 < 0) {
    cout << "Помилка: некоректний опір R3." << endl;
    return 1;
  }

  long double totalResistance = r1 + r2 + r3;
  cout << "Загальний опір ланцюга: " << totalResistance << " Ом." << endl;

  cout << "Для завершення натисніть клавішу <Enter>.";
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cin.get();

  return 0;
}
