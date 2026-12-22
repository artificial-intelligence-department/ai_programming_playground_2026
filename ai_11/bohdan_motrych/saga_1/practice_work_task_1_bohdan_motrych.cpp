#include <iostream>
#include <cmath>
using namespace std;

int main() {
    double m = 2; // Критерій 3: дійсна змінна із подвійною точністю
    double c = 1;
    double x = 1.2;
    double b = 0.7;

    double phi = sqrt(m * tan(x) + abs(c * sin(x))); // Критерій 14: математична операція та функція
    double xi = m * cos(b * x + sin(x)) + pow(c, 3);

    cout << "φ = " << phi << endl;
    cout << "ξ = " << xi << endl;

    return 0;
}