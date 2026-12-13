#include <iostream>
#include <cmath>

using namespace std;

int main() {
    // Критерій 4: цілочисельна константа - кількість значень рядків і стовпців
    const int ROWS = 13, COLS = 14;
    const double b = 1.5;
    const double hx = 0.21, ha = 0.1;
    
    // Критерій 6: одновимірний масив - зберігає всі значення x та a
    double xs[ROWS], av[COLS];
    // Критерій 7: двовимірний масив - таблиця значень для кожної пари x, a
    double y[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        xs[i] = 0.5 + i * hx;
    }
    for (int j = 0; j < COLS; j++) {
        av[j] = -0.1 - j * ha;
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (xs[i] < b) {
                y[i][j] = sin(fabs(av[j] * xs[i] + pow(b, av[j])));        
            } else {
                y[i][j] = cos(fabs(av[j] * xs[i] - pow(b, av[j])));
            }
        }
    }

    for (int i = 0; i < ROWS; i++) { 
        for (int j = 0; j < COLS; j++) {
            cout << "x = " << xs[i] << "; a = " << av[j] << "; y = " << y[i][j] << endl;
        }
    }
    return 0;
}