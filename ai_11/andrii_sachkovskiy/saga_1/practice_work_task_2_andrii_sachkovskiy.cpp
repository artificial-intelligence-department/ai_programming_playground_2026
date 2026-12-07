// Andrii Sachkovskyi AI-11 Task 2 variant 10
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;
int main(){
    float Hx = 0.31;
    // цілочисельна змінна int: параметр a з умови — ціле число
    int a = 2;
    // цілочисельні константи: b і c за умовою не змінюються
    const int b = 3, c = 7;
    // цикл for: перебирає x від 0 до 5 з кроком Hx
    for (float i = 0 ; i <= 5; i+=Hx){
        float x = i ;
        // розгалуження if / else if / else: вибір формули y залежно від x
        if (x<2){
        float first = pow(a, b - x) + c ;
        cout<<"x = "<<left<<setw(8)<<x;
        cout<<"y = "<<first<<endl;
        }
else if (2<=x && x<=4)
{
    float second = pow(b, c - x)+a;
        cout<<"x = "<<left<<setw(8)<<x;
        cout<<"y = "<<second<<endl;
    }
    else {
           float third = pow(c , a-x) + b ;
    cout<<"x = "<<left<<setw(8)<<x;
        cout<<"y = "<<third<<endl;
    }}
}