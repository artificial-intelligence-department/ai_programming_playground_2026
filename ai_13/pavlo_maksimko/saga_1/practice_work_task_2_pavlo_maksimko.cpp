#include <iostream>
#include <cctype>

using namespace std;

const int POINTS_COUNT = 5;

//Вимога: власна структура даних - точка на площині з координатами x та y
struct Point
{
    double x;
    double y;
};

struct Circle
{
    Point center;
    double radius;
};

bool readDouble(double &number);
void inputPoint(Point &point, int number);
bool isInCircle(const Point *point, const Circle *circle);

int main()
{
    Circle circle;
    cout << "Введіть координати центру кола (a, b):" << endl;
    inputPoint(circle.center, 0);

    //Вимога: цикл do while - повторюємо введення радіуса, поки він не буде додатним числом
    bool correct;
    do
    {
        cout << "Введіть радіус кола R: ";
        correct = readDouble(circle.radius);
        if(!correct || circle.radius <= 0)
        {
            cout << "Помилка: Радіус повинен бути додатним числом!" << endl;
            correct = false;
        }
    }
    while(!correct);

    //Вимога: одновимірний масив - зберігає всі введені точки
    Point points[POINTS_COUNT];
    cout << "Введіть координати " << POINTS_COUNT << " точок:" << endl;
    //Вимога: цикл for - проходимо по всіх точках масиву
    for(int i = 0; i < POINTS_COUNT; i++)
    {
        inputPoint(points[i], i + 1);
    }

    int count = 0;
    cout << "Коло: центр (" << circle.center.x << "; " << circle.center.y << "), R = " << circle.radius << endl;
    for(int i = 0; i < POINTS_COUNT; i++)
    {
        cout << "Точка " << i + 1 << " (" << points[i].x << "; " << points[i].y << ")";
        //Вимога: умовні оператори та розгалуження - перевіряємо, чи потрапляє точка в коло
        if(!isInCircle(&points[i], &circle))
        {
            cout << " не потрапляє в коло" << endl;
            continue;
        }
        cout << " потрапляє в коло" << endl;
        count++;
    }

    if(count == 0) cout << "Жодна точка не потрапила в коло." << endl;
    else cout << "Усього в коло потрапило точок: " << count << endl;

    return 0;
}

bool readDouble(double &number)
{
    //Вимога: оператори введення та виведення даних - cin зчитує числа, cout виводить підказки і результати
    cin >> number;
    if(cin.fail() || (cin.peek() != EOF && !isspace(cin.peek())))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

void inputPoint(Point &point, int number)
{
    bool correct;
    do
    {
        if(number == 0) cout << "a b > ";
        else cout << "Точка " << number << " (x y) > ";
        correct = readDouble(point.x) && readDouble(point.y);
        if(!correct) cout << "Помилка: Координати повинні бути двома числами!" << endl;
    }
    while(!correct);
    return;
}

//Вимога: вказівники - функція отримує адреси точки і кола, а не їх копії
bool isInCircle(const Point *point, const Circle *circle)
{
    double dx = point->x - circle->center.x;
    double dy = point->y - circle->center.y;
    return dx * dx + dy * dy <= circle->radius * circle->radius;
}
