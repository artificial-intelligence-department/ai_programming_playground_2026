#include <iostream>
#include <iomanip>

using namespace std;

// 12. В коді використано рекурсивну функцію — для обчислення квадрата числа через рекурентну формулу n^2 = (n-1)^2 + 2n - 1
int recursiveSquare(int n) {
    if (n == 0) {
        return 0;
    }
    return recursiveSquare(n - 1) + 2 * n - 1;
}

int main() {
    const int COUNT = 10;
    const int COLS = 2;

    int startNum = 0;

    // 8. В коді використаний do while цикл — для перевірки введення та гарантії, що початкове число є цілим і позитивним (> 0)
    do {
        cout << "Введiть початкове цiле позитивне число (введiть 1 для перших 10 чисел): ";
        cin >> startNum;
    } while (startNum <= 0);

    // 6. В коді використаний одновимірний масив — для лінійного збереження обчислених квадратів перших 10 чисел
    int squares[COUNT];

    // 7. В коді використаний двовимірний масив — для формування таблиці відповідності «число — його квадрат»
    int table[COUNT][COLS];

    int* ptr = squares;

    // 10. В коді використаний for цикл — для заповнення масивів квадратами чисел та їх подальшого табличного виведення
    for (int i = 0; i < COUNT; i++) {
        int currentNumber = startNum + i;

        *(ptr + i) = recursiveSquare(currentNumber);

        table[i][0] = currentNumber;
        table[i][1] = *(ptr + i);
    }

    cout << "\nТаблиця квадратiв перших " << COUNT << " цiлих позитивних чисел:" << endl;
    cout << "-------------------------" << endl;
    cout << setw(10) << "Число" << " | " << setw(10) << "Квадрат" << endl;
    cout << "-------------------------" << endl;

    for (int i = 0; i < COUNT; i++) {
        cout << setw(10) << table[i][0] << " | " << setw(10) << table[i][1] << endl;
    }
    cout << "-------------------------" << endl;

    return 0;
}