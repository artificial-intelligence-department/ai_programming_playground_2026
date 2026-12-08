// Завдання 2, варіант 6
#include <iostream>
#include <cmath>
using namespace std;


const int N = 13;


struct Point
{
    double x;
    double y;
    int branch;
};


int main()
{


    double a = 5.3;
    double y = 1.1;
    double h = 0.5;


    Point table[N]; // [6] одновимірний масив структур
    int count = 0;  // [1] ціла змінна - скільки точок порахували


    for (int i = 0; i < N; i++)
    {
        double x = -3 + i * h;


        if (x * x + y * y <= a * a)
        {
            if (x == 0)
            {
                cout << "При x = 0 ділення на нуль, пропускаємо" << endl;
                continue; 
            }
            table[count].x = x;
            table[count].y = x / (15 * x * x);
            table[count].branch = 1;
        }
        else
        {
            table[count].x = x;
            table[count].y = x * x + exp(x); 
            table[count].branch = 2;
        }
        count++;
    }


    cout << "x\ty\t\tгілка" << endl;


    Point *p = table;
    for (int i = 0; i < count; i++)
    {
        cout << p->x << "\t" << p->y << "\t" << p->branch << endl;
        p++; 
    }


    return 0;
}
