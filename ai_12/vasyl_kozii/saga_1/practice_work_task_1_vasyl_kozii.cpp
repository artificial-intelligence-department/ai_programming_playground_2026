#include <iostream>
#include <cmath>
using namespace std;
int main()
{
    //в коді використана як мінімум одна дійсна змінна, бо вхідні дані дійсні
    float x=1.82;
    float y=18.5;
    float z=-3.4;
    //в коді використана як мінімум одна дійсний з подвійною точністю змінна, бо там багато операцій, які можуть дати похибки
    double gamma=abs(pow(x, y/x)-pow(y/x, 1.0/3));
    double fi=(x-y)*(y-z/(y-x))/(1+pow(y-x, 2));
    cout <<"gamma=" <<gamma <<endl;
    cout <<"fi=" <<fi <<endl;
}