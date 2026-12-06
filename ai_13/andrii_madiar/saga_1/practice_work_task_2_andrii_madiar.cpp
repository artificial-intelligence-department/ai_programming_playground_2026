#include <cstdio>
#include <cmath>
using namespace std;
const double a = 0.75, b = 1.19, c = -2.5;
int main(){
    double x, y;
    //критерій 10, цикл for бо ми заздалегідь знаємо коли треба зупинитися і за скільки дій
    //критерій 1, цілочисельна змінна і щоб не було похибок дробових чисел
    for(int i = 0; i<10; i++){
        //критерій 5 оператор розгалудження бо в нас відповідь залежить від значення x
        x = i * 0.1;
        if(x < 0.5){
            y = a * x + b * cos(x);
        }else if(x >= 0.5 && x < 1.0){
            y = b * pow(x, 2) + c * sin(2 * x);
        }
        printf("При x =  %.2f, y = %.6f\n", x, y);
    }
    return 0;
}