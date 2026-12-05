#include <iostream>
#include <cmath>
using namespace std;

int main(){
    // Критерій 3: double для збереження дійсних чисел подвійної точності
    double x;
    double y;
    double a;
    double b;
    // Критерій 15: cin та cout для введення даних і виведення результатів
    cin>>x>>y;
    // Критерій 14: математичні операції та функції для обчислення виразів
    a = (sqrt(fabs(x-1)) - sqrt(y))/ (1 + (pow(x,2)/2) + (pow(y,2)/4));
    b = 1/tan(exp(x+3));
    cout<<"a = "<<a<<endl;
    cout<<"b = "<<b<<endl;

    return 0;
}
