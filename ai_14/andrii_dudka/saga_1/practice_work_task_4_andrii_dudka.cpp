#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

int main()
{
    // Критерій: константа типу int
    const int MAX_N = 1000000;
    // Критерій: змінна типу int для кількості членів ряду
    int n;

    cout << "Сума ряду 1 + 1/2 + 1/3 + ... + 1/n" << endl;
    bool valid = false;
    do
    {
        cout << "Введіть кількість членів ряду n (1.." << MAX_N << "): ";
        cin >> n;
        if (cin.fail() && cin.eof())
        {
            cout << endl << "Ввід завершено, обчислення неможливе" << endl;
            return 1;
        }
        valid = !cin.fail() && n >= 1 && n <= MAX_N;
        cin.clear();
        string rest;
        getline(cin, rest);
        if (rest.find_first_not_of(" \t\r") != string::npos)
        {
            valid = false;
        }
        if (!valid)
        {
            cout << "Помилка: n має бути цілим числом від 1 до " << MAX_N << endl;
        }
    } while (!valid);

    double sum = 0.0;
    int i = 1;
    // Критерій: цикл while для накопичення суми
    while (i <= n)
    {
        sum += 1.0 / i;
        i++;
    }

    cout << fixed << setprecision(6);
    cout << "Сума перших " << n << " членів ряду: " << sum << endl;

    return 0;
}
