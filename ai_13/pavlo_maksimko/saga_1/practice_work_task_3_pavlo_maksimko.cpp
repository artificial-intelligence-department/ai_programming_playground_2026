#include <iostream>
#include <iomanip>
#include <cctype>
#include <cmath>

using namespace std;

const int SECONDS_IN_MINUTE = 60;
const int SECONDS_IN_HOUR = 3600;
const int METERS_IN_KM = 1000;

bool readInt(int &number, int MAX, int MIN);
bool readDouble(double &number);
void runningSpeed();
void resistance();

int main()
{
    cout << fixed << setprecision(2);

    //Вимога: цикл while - меню повторюється, поки користувач не вибере вихід
    while(true)
    {
        cout << endl << "========== МЕНЮ ==========" << endl;
        cout << "1 - Обчислення швидкості бігу" << endl;
        cout << "2 - Обчислення опору електричного кола" << endl;
        cout << "0 - Вийти" << endl;
        cout << "Ваш вибір > ";

        int choice;
        //Вимога: оператори break і continue - continue повертає на початок меню при неправильному пункті, break виходить з меню
        if(!readInt(choice, 2, 0))
        {
            if(cin.eof()) break;
            cout << "Помилка: Пункт меню повинен бути цілим числом від 0 до 2!" << endl;
            continue;
        }

        if(choice == 0) break;
        if(choice == 1) runningSpeed();
        else resistance();
    }

    cout << "Роботу завершено." << endl;
    return 0;
}

bool readInt(int &number, int MAX, int MIN)
{
    long long value;
    cin >> value;
    if(cin.fail() || (cin.peek() != EOF && !isspace(cin.peek())))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    if(value > MAX || value < MIN) return false;
    number = (int)value;
    return true;
}

bool readDouble(double &number)
{
    cin >> number;
    if(cin.fail() || (cin.peek() != EOF && !isspace(cin.peek())))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

void runningSpeed()
{
    cout << "Обчислення швидкості бігу." << endl;

    double distance;
    cout << "Введіть довжину дистанції (метрів) > ";
    if(!readDouble(distance) || distance <= 0)
    {
        cout << "Помилка: Дистанція повинна бути додатним числом!" << endl;
        return;
    }

    double time;
    cout << "Введіть час (хвилин.секунд) > ";
    if(!readDouble(time) || time <= 0)
    {
        cout << "Помилка: Час повинен бути додатним числом у форматі хвилин.секунд!" << endl;
        return;
    }

    //Вимога: цілочисельні змінні - хвилини і секунди виділяємо з дробового числа (3.25 -> 3 хв 25 сек)
    int minutes = (int)time;
    int seconds = (int)round((time - minutes) * 100);
    if(seconds >= SECONDS_IN_MINUTE)
    {
        cout << "Помилка: Кількість секунд повинна бути від 0 до 59!" << endl;
        return;
    }
    int totalSeconds = minutes * SECONDS_IN_MINUTE + seconds;
    if(totalSeconds == 0)
    {
        cout << "Помилка: Час не може дорівнювати нулю!" << endl;
        return;
    }

    float speed = (distance / METERS_IN_KM) / ((double)totalSeconds / SECONDS_IN_HOUR);

    cout << "Дистанція: " << distance << " м" << endl;
    cout << "Час: " << minutes << " хв " << seconds << " сек = " << totalSeconds << " сек" << endl;
    cout << "Швидкість бігу = " << speed << " км/година" << endl;
    return;
}

void resistance()
{
    cout << "Обчислення опору електричного кола." << endl;

    double V, I;
    cout << "Введіть напругу (В) > ";
    if(!readDouble(V) || V < 0)
    {
        cout << "Помилка: Напруга повинна бути невід'ємним числом!" << endl;
        return;
    }
    cout << "Введіть силу струму (А) > ";
    if(!readDouble(I) || I <= 0)
    {
        cout << "Помилка: Сила струму повинна бути додатним числом (на нуль ділити не можна)!" << endl;
        return;
    }

    double R = V / I;
    cout << "Опір електричного кола = " << R << " Ом" << endl;
    return;
}
