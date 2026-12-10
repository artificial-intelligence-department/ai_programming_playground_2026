#include <iostream>
#include <cmath>
using namespace std;

// Ініціалізовую цілочисельні константи для того, щоб позбутися магічних чисел в коді:
const int a = 5;
const int b = 3;
const int upperBoundX = 2;

int main()
{
    double x = 1.0;
    double hx = 0.1;
    // Використовую цикл while для проведення математичних обчислень:
    while (x <= upperBoundX + hx/2)
    {
        // Використовую оператори розгалуження if/else для перевірки умови на кожній ітерації циклу:
        if(abs(x) < (a/(double)b)){
            double absValue = abs(a * x + b);
            double setSin = sin(absValue);
            cout << "sin( " << x << ") : " << setSin << endl;
        }
        else{
            double absValue = abs(a * x - b);
            double setCos = cos(absValue);
            cout << "cos( " << x << ") : " << setCos << endl;
        }
        x += hx;
    }
    
}