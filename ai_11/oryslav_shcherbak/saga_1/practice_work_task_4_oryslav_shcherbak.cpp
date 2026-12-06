#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

/*
Завдання 4, варіант 17
Група: ШІ-11
Автор: Щербак Орислав
*/

int main() {
    srand(time(nullptr));
    // Критерій 4: в коді використана як мінімум одна цілочисельна константа
    const int SIZE = 10;
    const int COUNT = 3;
    // Критерій 6: в коді використаний одновимірний масив 
    int arr[SIZE];
    // Критерій 10: в коді використаний for цикл 
    for (int i = 0; i < COUNT; i++) {
        int sum = 0;
        cout << "Послідовність " << i + 1 << ": ";
        for (int j = 0; j < SIZE; j++) {
            arr[j] = rand() % 10 + 1;
        }
        for (int j = 0; j < SIZE; j++) {
            cout << arr[j] << " ";
            sum += arr[j];
        }
        double average = (double)sum / SIZE;
        cout << endl << "Середнє арифметичне: " << average;
        cout << endl;
    }

    return 0;
}