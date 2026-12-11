// Варіант 19 
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// рекурсивна функція. Виводить рядки таблиці від i до кінця масиву(12)
void printTable(const double x[], const double y[], int i, int n) {
    if (i >= n) return;   
    cout << setw(6) << x[i] << setw(8) << y[i] << endl;
    printTable(x, y, i + 1, n);
}

int main() {
    const int N = 17;    

    // одновимірні масиви для зберігання аргументів і значень функції(6)
    double x[N], y[N];


    for (int i = 0; i < N; i++) {
        x[i] = -4 + i * 0.5;
        y[i] = fabs(x[i]);
    }

    cout << fixed << setprecision(1);
    cout << "Таблиця значень функції y = |x|" << endl;
    cout << "     x       y" << endl;

    //  цикл do while, перший прохід гарантовано виконається.(8)
    //  continue пропускає непарні точки, break зупиняє цикл(11)
    int i = 0;
    cout << "--- Цілі значення x ---" << endl;
    do {
        if (i % 2 != 0) {      
            i++;
            continue;          
        }
        if (x[i] > 4) break;  
        cout << setw(6) << x[i] << setw(8) << y[i] << endl;
        i++;
    } while (i < N);

    cout << endl << "--- Повна таблиця ---" << endl;
    printTable(x, y, 0, N);

    // двовимірний масив: рядок - точка, стовпець 0 - x, стовпець 1 - y (7)
    double table[N][2];
    double sum = 0;
    for (int j = 0; j < N; j++) {
        table[j][0] = x[j];
        table[j][1] = y[j];
        sum += table[j][1];
    }
    cout << endl << "Сума значень y: " << sum << endl;


    return 0;
}