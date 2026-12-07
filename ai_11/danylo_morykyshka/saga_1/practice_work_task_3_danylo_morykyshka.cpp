#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
struct Coordinates
{
    double x;
    double y;
};
struct Item
{
    int count;
    // Використовую тип даних float для обробки ціни продукта, для якої кілікість значущих цифр(7) є достатньою:
    float price;
};

const int MAX_COUNT_ANGELS = 3;
const int MAX_COUNT_OF_OPERATIONS = 2;
int main()
{
    // Після реалізації структури Coordinates я створюю масив об'єктів який буде зберігати координати всіх вершин:
    Coordinates triangle[3];
    int i = 0;
    cout << "Обчислення площі трикутника." << endl;
    cout << "Введіть координати кутів" << endl << "(числа розділяйте пропуском):" << endl;
    // Використовую цикл do while для зчитування координат вершин трикутника:
    do{
         cout << "x" << i + 1 << ", y" << i + 1 << " > ";
        cin >> triangle[i].x >> triangle[i].y;
        i++;
    }while(i < MAX_COUNT_ANGELS);
    double expr1 = (triangle[0].x *(triangle[1].y - triangle[2].y ));
    double expr2 = (triangle[1].x *(triangle[2].y - triangle[0].y ));
    double expr3 = (triangle[2].x *(triangle[0].y - triangle[1].y ));
    double S = (fabs(expr1 + expr2 + expr3))/2.0;
    cout << "Площа трикутника: " << setprecision(2) << fixed << S << " кв.см." << endl;
    cout << "\nОбчислення вартості покупки.\n";
    Item copybook;
    Item pencil;
    cout << "Кількість зошитів: ";
    cin >> copybook.count;
    cout << "Ціна одного зошита: ";
    cin >> copybook.price;
    cout << "Кількість олівців: ";
    cin >> pencil.count;
    cout << "Ціна одного олівця: ";
    cin >> pencil.price;
    double generalCost = copybook.count * copybook.price + pencil.count*pencil.price;
    cout << "Загальна вартість: " << setprecision(2) << fixed << generalCost << endl;
}