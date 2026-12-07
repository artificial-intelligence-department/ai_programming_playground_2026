#include <iostream>
// Підключаю бібліотеку cmath для здійснення необхідних математичних операцій:
#include <cmath>
using namespace std;
int main()
{
    /*
     * Для отримання більш точно результату всі обчислення я виконую, 
     * з використанням проміжних змінних типу double:
    */
    double a = 1.1;
    double b = 0.004;
    double x = 0.2;
    double squaredA = pow(a, 2);
    double setSin = sin(squaredA);
    double cubedSin = pow(setSin, 3);
    double dividisionRoot = cbrt(x/b);
    double y = cubedSin - dividisionRoot;
    double divisionSquare = (pow(x, 2))/a;
    double multipCube = pow(x + b, 3);
    double setCos = cos(multipCube);
    double squaredCos = pow(setCos, 2);
    double z = divisionSquare + squaredCos;
    cout << "y: " << y << endl;
    cout << "z: " << z << endl;

}