#include <cmath>
#include <cstdio>

using namespace std;

int main() {

    const int a = 1;   // Критерій 4 - в коді використана як мінімум одна цілочисельна константа, щоб її випадково не змінили

    const int b = 2;

    const double hx = 0.1;

    const double hy = 0.2;

    double z = 0;

    for (int i = 0; i <= 10; i++) {          // Критерій 10 - в коді використаний for цикл , для повторень
        double x = 1 + i * hx;
        for (int j = 0; j <= 5; j++){
            double y = 1 + j * hy;

            if (x + y <= 1){
                z = pow(a, x) + pow(b, y);
            }
            else {
                z = a * pow(x, 2) + log(b*x*y);
            }

            printf("x = %.2f   y = %.2f   z = %.9f \n", x , y , z);
        }
    }


return 0;
}
