#include <iostream>
#include <cmath>
using namespace std;

int main(){
    // Критерій 3: double для обчислень з подвійною точністю.
    double a = 10.2, b = 9.3, x = 2.4, c = 0.5;
    double K, M;

    // Критерій 14: математичні функції для обчислення виразів.
    K = log(a + pow(x, 3)) + pow(sin(x / b), 2);
    M = exp(-c * x) * (x + cbrt(x + a)) / (x - sqrt(abs(x - b)));

    cout << "K = " << K << endl;
    cout << "M = " << M << endl;

    return 0;
}