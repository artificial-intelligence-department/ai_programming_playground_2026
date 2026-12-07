#include <iostream>
#include <iomanip>

using namespace std;

// [Критерій 12] Рекурсивна функція: послідовно додає елементи масиву через рекурсивні виклики.
void recursive(double* sum_ptr, const double* nums, int index, int count, float weight) {
    if (index >= count) {
        return;
    }

    // [Критерій 17] Вказівники: оновлює суму напряму за вказівником sum_ptr.
    *sum_ptr += nums[index] * static_cast<double>(weight);
    recursive(sum_ptr, nums, index + 1, count, weight);
}

int main() {
    int count = 0;

    // [Критерій 2] Дійсна змінна: зберігає ваговий коефіцієнт типу float.
    float weight = 1.0f;

    double sum = 0.0;
    double avg = 0.0;

    // [Критерій 8] do while цикл: гарантує хоча б одну спробу введення коректної кількості чисел.
    do {
        cout << "Введіть кількість чисел (> 0): ";
        cin >> count;
        if (count <= 0) {
            cout << "Кількість чисел повинна бути більшою за 0.\n";
            continue; // [Критерій 11] Оператор continue: переходить до наступної ітерації перевірки вводу.
        }
        break; 
    } while (true);

    double* nums = new double[count];

    int i = 0;
    // [Критерій 9] while цикл: зчитує введені числа по черзі до заповнення масиву.
    while (i < count) {
        cout << "Введіть число " << (i + 1) << ": ";
        cin >> nums[i];
        i++;
    }

    recursive(&sum, nums, 0, count, weight);

    avg = sum / count;

    // [Критерій 7] Двовимірний масив: зберігає суму та середнє арифметичне.
    double stats[1][2];
    stats[0][0] = sum;
    stats[0][1] = avg;

    cout << fixed << setprecision(2);
    cout << "Середнє арифметичне: " << stats[0][1] << '\n';

    delete[] nums;
    return 0;
}