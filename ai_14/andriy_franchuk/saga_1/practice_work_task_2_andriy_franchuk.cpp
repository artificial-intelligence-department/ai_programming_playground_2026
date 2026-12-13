#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    double x_start = 1.0;
    double x_end = 4.0;
    double h_x = 0.5;

    cout << fixed << setprecision(6);
    cout << "x\t\ty\n";
    // Критерій 10: в коді використаний for цикл - проходиться по всі потрібним x
    for (double x = x_start; x <= x_end; x+=h_x) {
        double z = fabs(x)+pow(x, 3);
        double y = sin(pow((2+x), 2))*z;
        if(x == -2){
            cout << "Ділення на 0" << endl;
            break;
        }else{
            y = y / (2+x);
        }
        cout << setprecision(1) << x << "\t\t" << setprecision(6) << y << "\n";
    }
    return 0;
}