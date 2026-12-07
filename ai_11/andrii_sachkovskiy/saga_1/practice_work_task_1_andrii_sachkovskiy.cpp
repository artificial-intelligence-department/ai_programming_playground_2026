// Andrii Sachkovskyi AI-11 Task 1 variant 21
#include <iostream>
#include <cmath>

using namespace std;
int main(){
// дійсні змінні float: значення a, b, x дробові
float a = 0.5;
float b = 3.1;
float x = 1.4;
// математичні операції (+, *, /) і функції pow, sin, exp, fabs, sqrt, cos, cbrt для обчислення α і ω за формулами
float firstA = pow(x , 2);
float secondA = a * firstA * sin(2*x);
float thirdA = exp(-2*x) * (x + b);
float fourA = secondA+thirdA;
float fiveA = fabs (fourA);
float sixA = sqrt(fiveA);

cout<<sixA<<endl;;

float firstW = pow(x,3);
float secondW = cos(firstW) * cos(firstW);
float thirdW = 1/secondW;
float fourW = cbrt(pow(a , 2) + pow (b , 2));
float fiveW = x/fourW;
float sixW  = thirdW - fiveW;
cout<<sixW<<endl;

}