#include <iostream>
using namespace std;
const int arrSize = 5;
double findSum(const double * arr, int arrSize);
int main()
{
    // Оголошую статичний одновимірний масив для зберігання дробивих чисел:
    double nums[arrSize];
    // Використовую цикл for для зчитування дробових чисел та зберігаю їх у масив:
    for (int i = 0; i < arrSize; i++)
    {
        // Використовую оператори введення та виведення для зчитування даних і виведенення на екран повідомлення:
        cout << "Введіть число " << i + 1 << " : ";
        cin >> nums[i];
    }
    // Для обчислення середнього арифметичного в якості аргументів передаю масив та його розмір:
    double average = findSum(nums, arrSize) / arrSize;
    cout << "Середнє арифметичне всіх чисел масиву: " << average << endl;
}
// Реалізовую функцію для пошуку суми всіх елементів масиву, в якості параметрів пердаю константний вказівник та розмір масиву:
double findSum(const double * arr, int arrSize)
{
    double sum = 0;
    for (int i = 0; i < arrSize; i++)
    {
        sum += *(arr + i);
    }
    return sum;
}