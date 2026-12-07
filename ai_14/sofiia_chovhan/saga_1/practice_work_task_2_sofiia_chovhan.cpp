/*Saga 1 Task 2  variant 24
Sofiia Chovhan AI-14 */
#include <iostream>
#include <cmath>
using namespace std;

int main(){
   // використано дійсний з подвійною точністю змінна
double x, y;
const double h = 0.1;
int count = 0;
//використаний for цикл 
for(x = 0.3; x <= 5.0; x+=h){
    y = cos(pow(x, 2)) * exp(-x);
    //умовні оператори та розгалуження
    if(y < 0){
        count ++;
    }
}
cout << count;
    return 0;
}