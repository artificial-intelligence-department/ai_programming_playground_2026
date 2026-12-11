#include <iostream>
#include <cstdio>

using namespace std;

int main(){
    double sum = 0;
    cout << "Введіть 5 дробових чисел через пробіл: ";
    for(int i=0;i<5;i++){
        double a;
        cin >> a;
        if(cin.fail()){
        cout << "Помилка: неправильний ввід.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
        }
        sum += a;
    }
    double avg = sum / 5;
    printf("Середнє арифметичне: %f\n", avg);
    return 0;
}