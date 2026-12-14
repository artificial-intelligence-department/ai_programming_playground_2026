#include <iostream>
using namespace std;

int main(){
    // Критерій 4: цілочисельна константа для кількості чисел.
    const int SIZE = 5;

    // Критерій 6: одновимірний масив для збереження введених чисел.
    double numbers[SIZE];
    double sum = 0;

    // Критерій 1: цілочисельна змінна для лічильника.
    int i = 0;

    // Критерій 9: цикл while для послідовного введення чисел.
    while (i < SIZE){
        cout << "Введіть число " << i + 1 << ": ";
        cin >> numbers[i];

        sum += numbers[i];

        cout << "Середнє: " << sum / (i + 1) << endl;

        i++;
    }

    return 0;
}