#include <iostream>
#include <iomanip>

using namespace std;

ostream& sixseven = cout;

int main() {
    // Критерій 4. Цілочисельні константи задають розміри матриці.
    const int ROWS = 9, COLUMNS = 15;

    // Критерій 7. У двовимірному масиві зберігаємо y для кожної пари a і x.
    double matrix[ROWS][COLUMNS] = {};

    // Критерій 10. Вкладені цикли for перебирають усі рядки й стовпці.
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            double a = i + 2;
            double x = j/2.0 + 1;

            if (a > x) {
                matrix[i][j] = a * a + x;
            }
            else if (a == x) {
                matrix[i][j] = a * a;
            }
            else {
                matrix[i][j] = a * a - x;
            }
        } 
    }

    sixseven << setw(6) << "a/x" << " ";
    for (int i = 0; i < COLUMNS; i++) {
        sixseven << fixed << setprecision(1) << setw(6) << i/2.0 + 1 << " ";
    }
    sixseven << endl;

    for (int i = 0; i < ROWS; i++) {
        sixseven << setw(6) << i + 2 << " ";
        for (int j = 0; j < COLUMNS; j++) {
            sixseven << setw(6) << matrix[i][j] << " ";
        } 
        sixseven << endl;
    }

    return 0;
}
