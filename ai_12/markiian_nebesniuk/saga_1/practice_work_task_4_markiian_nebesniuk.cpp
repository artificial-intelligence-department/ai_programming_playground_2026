#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main() {
    srand(time(0));

    // Критерій 4: цілочисельні константи для задання кількості послідовностей та їхньої довжини
    const int rows = 3;
    const int cols = 10;

    // Критерій 7: двовимірний масив для збереження трьох послідовностей по десять випадкових чисел
    int arr[rows][cols];

    cout << fixed << setprecision(2);

    // Критерій 10: цикл for для генерації випадкових чисел, виводу послідовностей та підрахунку середнього
    for (int i = 0; i < rows; i++) {
        int sum = 0;
        cout << "Послідовність " << i + 1 << ": ";
        for (int j = 0; j < cols; j++) {
            arr[i][j] = rand() % 10 + 1;
            sum += arr[i][j];
            cout << arr[i][j] << " ";
        }
        double avg = (double)sum / cols;
        cout << endl << "Середнє арифметичне: " << avg << endl << endl;
    }

    return 0;
}