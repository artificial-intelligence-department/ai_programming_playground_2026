#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    double x, y;
    for (x = -4; x <=4; x+=0.5) {
        cout << "x = " << setw(4) << x << ",  y = " << fabs(x - 2) + fabs(x + 1) << endl;
    }
    return 0;
}