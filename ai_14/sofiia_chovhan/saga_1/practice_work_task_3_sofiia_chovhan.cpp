/*Saga 1 Task 3(1,2)  variant 18
Sofiia Chovhan AI-14 */
#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    // Task 1
    double x;
   //використана цілочисельна змінна
    int a, b;
    //використано виведення та введення даних
    cout << "Enter the number: ";
    cin >> x;
    b = floor(x);// перетворення в грн
    a = round((x - b) * 100); // перетворення в копійки
    cout << b << " грн " << a << " коп " << endl;

    // Task 2
    int KOL;
    int shift;
    int workday;
    int month;
    cout << "Enter the number of washers per hour: ";
    cin >> KOL;
    // за 8 год
    shift = KOL * (8 - 1);
    cout << "per 8 hours: " << shift << endl;
    // за двозмінний робочий день
    workday = shift * 2;
    cout << "per workday: " << workday << endl;
    // за місяць
    month = workday * (30 - 4);
    cout << "per month: " << month << endl;
    return 0;
}