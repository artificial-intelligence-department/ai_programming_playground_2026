#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    double b = 0.7;
    int m = 2;
    double x = 1.2;
    int c = 1;

    double phi1 = abs(c * sin(x));
    double phi2 = m * tan(x);
    double phi = sqrt(phi1 + phi2);
    cout << phi <<endl;
    double ksi1 = b * x + (sin(x));
    double ksi = (m * cos(ksi1)) + pow(c, 3);
    cout << ksi << endl;
    return 0;
}
