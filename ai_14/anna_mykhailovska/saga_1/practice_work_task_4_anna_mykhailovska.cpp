#include <iostream>
using namespace std;

int main() {
    double number, sum = 0;
    //Критерій 1: цілочисельна змінна рахує кількість введених чисел
    int i = 1;

    //Критерій 9: цикл while повторює введення та обчислення для п'яти чисел
    while (i <= 5) {
        cout << "Введіть число " << i << ": ";
        cin >> number;

        sum += number;

        cout << "Середнє арифметичне: " << sum / i << endl;
        i++;
    }
    return 0;
}