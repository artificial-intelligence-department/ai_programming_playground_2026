// Розрахункова робота SAGA 1. Завдання 4, варіант 16: випадкові числа та їх середнє арифметичне
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 10;

// Критерій «вказівники»: масив передається як вказівник на перший елемент, і функція заповнює його через *(arr + i)
void fillRandom(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        *(arr + i) = 1 + rand() % 10;
    }
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    // Критерій «одновимірний масив»: зберігає послідовність з 10 випадкових чисел
    int numbers[N];
    char answer;

    // Критерій «цикл do while»: перша послідовність генерується завжди, наступні — поки користувач відповідає y
    do
    {
        fillRandom(numbers, N);

        int sum = 0;
        cout << "\nПослідовність: ";
        for (int i = 0; i < N; i++)
        {
            cout << numbers[i] << " ";
            sum += numbers[i];
        }

        double average = static_cast<double>(sum) / N;
        cout << "\nСума: " << sum << "\n";
        cout << fixed << setprecision(2) << "Середнє арифметичне: " << average << "\n";

        cout << "Згенерувати ще одну послідовність? (y/n) > ";
        cin >> answer;
    } while (answer == 'y' || answer == 'Y');

    return 0;
}
