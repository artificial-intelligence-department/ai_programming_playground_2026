// варіант 15
#include <cctype>
#include <iostream>
#include <limits>

using namespace std;

// 4. Цілочисельна константа - розмір статичного масиву
const int MAX_N = 100;

// 12. Рекурсивна функція - сума елементів масиву
double sumArray(const double *arr, int n) {
  if (n <= 0) {
    return 0.0;
  }
  return arr[n - 1] + sumArray(arr, n - 1);
}

// 17. Вказівники - повернення мінімального і максимального значень через адреси
void findMinMax(const double *arr, int n, double *minVal, double *maxVal) {
  *minVal = arr[0];
  *maxVal = arr[0];
  for (int i = 1; i < n; ++i) {
    if (arr[i] < *minVal) {
      *minVal = arr[i];
    }
    if (arr[i] > *maxVal) {
      *maxVal = arr[i];
    }
  }
}

int main() {
  // 1. Цілочисельна змінна - кількість членів послідовності
  int n = 0;
  // 9. Цикл while - введення із валідацію, поки значення не коректні
  while (true) {
    cout << "Введіть кількість чисел у послідовності (1-" << MAX_N << "): ";
    if (cin >> n && n > 0 && n <= MAX_N && (cin.peek() == EOF || isspace(static_cast<unsigned char>(cin.peek())))) {
      // 11. break для виходу з циклу при валідному n
      break;
    }
    cout << "Помилка: кількість чисел повинна бути цілим числом від 1 до "
         << MAX_N << "." << endl;
    if (cin.eof()) {
      return 1;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }

  // 6. Одновимірний масив для збереження послідовності
  double arr[MAX_N];
  // 10. Цикл for для читання масиву
  for (int i = 0; i < n; ++i) {
    cout << "Введіть число " << (i + 1) << ": ";
    if (!(cin >> arr[i])) {
      cout << "Помилка: некоректне введення числа." << endl;
      return 1;
    }
  }

  // 3. Дійсна з подвійною точністю змінна - збереження суми масиву
  double sum = sumArray(arr, n);
  double minVal = 0.0;
  double maxVal = 0.0;
  findMinMax(arr, n, &minVal, &maxVal);

  // 2. Дійсна змінна - середнє арифметичне
  float mean = static_cast<float>(sum / n);
  cout << "Середнє арифметичне: " << mean << endl;
  cout << "Мінімальне число: " << minVal << endl;
  cout << "Максимальне число: " << maxVal << endl;

  return 0;
}
