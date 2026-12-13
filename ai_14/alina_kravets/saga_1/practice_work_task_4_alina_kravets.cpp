#include <iostream>

using namespace std;

int main()
{
    int n = 0;
    double sum = 0;

    cout << "Введіть кількість чисел: ";
    cin >> n;

    double *d = new double[n]; //Пункт 6 - одновимірний масив - послідовність чисел
                               //Пункт 17 - вказівник - динамічний масив
    cout << "Введіть числа: ";
    for (int i = 0; i < n; i++) //Пункт 10 - цикл for - введеня значень в масив, підрахунок суми значень
    {
        cin >> d[i];
    }

    for (int i = 0; i < n; i++)
    {
        sum += d[i];
    }

    double avg = sum/n;
    cout << "Середнє арифметичне: " << avg << endl;

    delete[] d;
    d = nullptr;

    return 0;
}