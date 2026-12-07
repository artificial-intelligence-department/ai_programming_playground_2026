#include <iostream>
#include <cmath>
using namespace std;

const int NX = 11, NY = 6; 

double calcZ(double x, double y, double a, double b){
    if (x + y <= 1) // Вимога 5: розгалуження формула залежить від x + y
        return pow(a, x) + pow(b, y);
    return a * x * x + log(b * x * y);
}

// Вимога 17: вказівники через адреси записуємо мінімум і максимум у змінні з main
void findMinMax(double z[][NY], double* mn, double* mx){
    *mn = *mx = z[0][0];
    for (int i = 0; i < NX; i++)
        for (int j = 0; j < NY; j++){
            if (z[i][j] < *mn) *mn = z[i][j];
            if (z[i][j] > *mx) *mx = z[i][j];
        }
}

int main(){
    double z[NX][NY]; // Вимога 7: двовимірний масив рядки - x, стовпці - y

    for (int i = 0; i < NX; i++){ // Вимога 10: цикл for перебираємо всі пари (x, y)
        double x = 1 + i * 0.1;
        cout << "x = " << x << ":\t";
        for (int j = 0; j < NY; j++){
            z[i][j] = calcZ(x, 1 + j * 0.2, 1, 2);
            cout << z[i][j] << "\t";
        }
        cout << endl;
    }

    double mn, mx;
    findMinMax(z, &mn, &mx);
    cout << "min z = " << mn << ", max z = " << mx << endl;
    return 0;
}