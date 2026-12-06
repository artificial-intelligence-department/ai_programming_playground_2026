#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main()
{
    cout << fixed << setprecision(2);

    float distance;
    float time;

    cout << "Обчислення швидкості бігу.\n";

    cout << "Введіть довжину дистанції (метрів) > ";
    cin >> distance;

    cout << "Введіть час (хвилин.секунд) > ";
    cin >> time;

    int minutes = (int)time;
    int seconds = round((time - minutes) * 100);
    int total = minutes * 60 + seconds;

    if(distance <= 0 || time <= 0 || seconds >= 60 || total <= 0) // 5. Умовні оператори та розгалуження для перевірки коректності введених даних
    {
        cout << "Помилка: некоректні значення";
        return 1;
    }

    float speed = (distance / 1000) / (total / 3600.0);

    cout << "Дистанція: " << distance << "м\n";
    cout << "Час: " << minutes << " хв " << seconds << " с = " << total << " с\n";
    cout << "Швидкість бігу = " << speed << " км/год\n";

    cout << "\nОбчислення опору струму\n";

    float U, I;
    
    cout << "Введіть напругу (Вольт) > ";
    cin >> U;

    cout << "Введіть силу струму (Ампер) > ";
    cin >> I;

    float R = U / I;

    cout << "Напруга: " << U << "В\n";
    cout << "Сила струму: " << I << " A\n";
    cout << "Опір = " << R << " Ом\n";

    return 0;
}