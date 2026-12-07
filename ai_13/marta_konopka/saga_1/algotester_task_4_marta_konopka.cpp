#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main(){

    double n, r;
    // Вимога 15: використано оператори виведення та введення даних
    cin >> n >> r;

    double min_radius = r / sqrt(n);
    cout << fixed << setprecision(6) << min_radius << endl;

    return 0;
}
