#include <iostream>
#include <cmath>
using namespace std;


// Критерій 13: параметри та аргументи функції, передача x
float func(float x){
    // Критерій 5: умовні оператори та розгалуження, вибір формули
    if(fabs(x)<=3){
        return sin(pow(x+0.4 , 2)) / (4 * x * x);
    }
    else{
        return pow(x, 4) + 2 * x * x * cos(x);
    }
}

int main(){
    // Критерій 2: дійсна змінна, межі інтервалу
    float xmin=-5;
    float xmax=5;
    // Критерій 10: for цикл, перебір значень x
    for(int i=xmin;i<=xmax;i++){
        if(i == 0){
            cout<<"\n"<<"Для значення "<<i<<" : ділення на нуль";
            continue;
        }
        cout<<"\n"<<"Для значення "<<i<<" : "<<func(i);
    }

    return 0;
}