#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Критерій: функції з параметрами та передачею аргументів
float readPositive(const char* prompt)
{
    float value = 0;
    bool valid = false;
    // Критерій: цикл do-while для повторного введення некоректних даних
    do
    {
        cout << prompt;
        // Критерій: введення та виведення даних (cin / cout)
        cin >> value;
        if (cin.fail() && cin.eof())
        {
            return -1;
        }
        valid = !cin.fail() && value > 0;
        cin.clear();
        string rest;
        getline(cin, rest);
        if (rest.find_first_not_of(" \t\r") != string::npos)
        {
            valid = false;
        }
        if (!valid)
        {
            cout << "Помилка: введіть одне число більше 0" << endl;
        }
    } while (!valid);
    return value;
}

int main()
{
    cout << "=== Обчислення 1: об'єм паралелепіпеда ===" << endl;
    cout << "Введіть початкові дані:" << endl;

    // Критерій: змінні типу float
    float length = readPositive("Довжина (см) > ");
    float width = length > 0 ? readPositive("Ширина (см) > ") : -1;
    float height = width > 0 ? readPositive("Висота (см) > ") : -1;
    if (length < 0 || width < 0 || height < 0)
    {
        cout << endl << "Ввід завершено, обчислення неможливе" << endl;
        return 1;
    }
    float volume = length * width * height;
    cout << fixed << setprecision(2);
    cout << "Об'єм: " << volume << " куб.см." << endl;

    cout << endl << "=== Обчислення 2: перерахунок ваги з фунтів у кілограми ===" << endl;
    float pounds = readPositive("Вага (фунти) > ");
    if (pounds < 0)
    {
        cout << endl << "Ввід завершено, обчислення неможливе" << endl;
        return 1;
    }
    float kilograms = pounds * 405.9f / 1000.0f;
    cout << setprecision(3);
    cout << pounds << " фунт. = " << kilograms << " кг" << endl;

    return 0;
}
