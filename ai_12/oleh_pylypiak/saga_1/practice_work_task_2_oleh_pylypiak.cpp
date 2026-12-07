#include <iostream>
#include <cmath>
using namespace std;

int main(){
    //2. Використані дійсні змінні для зберігання меж діапазону та кроку зміни аргументу
    float minX=0.3;
    float maxX=5.0;
    float Hx=0.1;
    int kilkistminusovyhY=0;
    //10. Використаний цикл for для перебору значень аргументу x на заданому відрізку з кроком 0.1
    for(float x=minX; x<=maxX; x+=Hx){
        double y = cos(pow(x, 2)) * exp(-x);
        //5. Використані умовні оператори та розгалуження для перевірки, чи є значення функції негативним
        if(y<0){
            kilkistminusovyhY++;
        }
    }
    cout << "Кількість негативних значень функції: "<< kilkistminusovyhY << endl;
    return 0;
}