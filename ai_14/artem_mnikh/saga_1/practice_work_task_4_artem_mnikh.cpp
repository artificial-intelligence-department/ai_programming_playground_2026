#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// 12. Використав рекурсивну функцію, щоб порахувати суму елементів масиву без циклу
// 17. Використав вказівник (int* arr), щоб функція напряму читала елементи масиву з пам'яті
int sumArray(int* arr, int n) {
    if (n <= 0) {
        return 0;
    }
    return arr[n - 1] + sumArray(arr, n - 1);
}

int main() {
    srand(time(0));

    int seq[10];
    cout << "Згенеровані числа: ";

    for (int i = 0; i < 10; i++) {
        seq[i] = rand() % 10 + 1;
        cout << seq[i] << " ";
    }

    int sum = sumArray(seq, 10);
    double average = sum / 10.0;

    cout << "\nСереднє арифметичне: " << average << endl;

    return 0;
}