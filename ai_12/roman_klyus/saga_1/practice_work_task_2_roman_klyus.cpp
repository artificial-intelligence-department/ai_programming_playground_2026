#include <cstdio>
#include <cmath>
using namespace std;

int main() {
    const double b = 1.5;
    const double eps = 1e-9;

    printf("+-------+-------+----------+\n");
    printf("|   a   |   x   |    y     |\n");
    printf("+-------+-------+----------+\n");
    for (double a = -1.4; a <= -0.1 + eps; a += 0.1) {
        for (double x = 0.5; x <= 3.1 + eps; x += 0.21) {
            double y;
            if (x < b) y = sin(fabs(a * x + pow(b, a)));
            else y = cos(fabs(a * x - pow(b, a)));
            printf("| %5.2f | %5.2f | %8.5f |\n", a, x, y);
        }
    }
    printf("+-------+-------+----------+\n");
}