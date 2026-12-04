#include <iostream>
#include <cmath>

using namespace std;

int main(){
    // змінні double, дійсні з подвійною точністю (критерій 3)
    const double x = -2.9, a = 1.5, b = 15.5;

    // тут pow cos і sqrt, математичні функції і дії (критерій 14)
    double y = pow(cos(pow(x,3)),2) - x/(sqrt(pow(a,2)+pow(b,2)));

    double P = sqrt(pow(x,2)+b)-(pow(b,2)*pow(sin(x+a),3)/x/y);

    cout << "y = " << y << endl;
    cout << "P = " << P << endl;
}