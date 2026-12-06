#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const double A = 1.1;
const double B = 0.004;
const double X = 0.2;

const int PRECISION = 6;

double calcY(double a, double b, double x);
double calcZ(double a, double b, double x);
float calcZFloat(float a, float b, float x);

int main()
{
    cout << "Обчислення значень y та z (варіант 14)" << endl;
    cout << "y = sin^3(a^2) - cbrt(x / b)" << endl;
    cout << "z = x^2 / a + cos^2((x + b)^3)" << endl;
    cout << fixed << setprecision(PRECISION);
    cout << "Вхідні дані: a = " << A << ", b = " << B << ", x = " << X << endl;

    //Вимога: дійсні змінні подвійної точності (double) - основні результати обчислень y та z
    double y = calcY(A, B, X);
    double z = calcZ(A, B, X);

    //Вимога: дійсна змінна (float) - показує, що float зберігає менше знаків після коми, ніж double
    float zFloat = calcZFloat(A, B, X);

    cout << "Результат:" << endl;
    cout << "y = " << y << endl;
    cout << "z = " << z << endl;
    cout << "z (float) = " << zFloat << endl;
    cout << "Різниця між double і float: " << setprecision(PRECISION * 2) << fabs(z - zFloat) << endl;

    return 0;
}

double calcY(double a, double b, double x)
{
    //Вимога: математичні операції та функції sin, pow, cbrt з бібліотеки cmath
    double sinA = sin(a * a);
    double y = pow(sinA, 3) - cbrt(x / b);
    return y;
}

double calcZ(double a, double b, double x)
{
    double cosPart = cos(pow(x + b, 3));
    double z = x * x / a + cosPart * cosPart;
    return z;
}

float calcZFloat(float a, float b, float x)
{
    float cosPart = cosf(powf(x + b, 3));
    float z = x * x / a + cosPart * cosPart;
    return z;
}
