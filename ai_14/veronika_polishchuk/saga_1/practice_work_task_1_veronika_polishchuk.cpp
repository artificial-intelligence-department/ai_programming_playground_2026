#include <iostream>
#include <cmath>


using namespace std;


int main(){
   // Вимога 2: дійсна змінна типу float.
   // Використана, бо вхідні дані дробові.
   float a = 0.3, b = 0.9, x = 0.53;
   float Y, R;


   // Вимога 14: математичні операції (+, -, *, /) та математичні функції
   // (pow, cos, sin, fabs, sqrt). Потрібні, щоб обчислити Y, R за формулою із завдання.
   Y = (pow(a, 2*x) + pow(b, -x) * cos(a+b) * x) / fabs(x+1);


   R = sqrt(x * x + b) - b * b * pow(sin(x + a), 3) / x;


   cout << "Y = " << Y << endl;
   cout << "R = " << R << endl;
   return 0;
}
