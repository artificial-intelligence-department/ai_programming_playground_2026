#include <iostream>
using namespace std;

int main(){

    // 7. В коді використаний двовимірний масив - зберігає таблицю з 5 непарних чисел та їхніх квадратів
    int m[5][2];

    int count = 0;

    // 10. В коді використаний for цикл - знаходить перші 5 непарних чисел і заповнює рядки масиву
    for(int i = 0; count < 5; i++){
        if(i % 2 != 0){
            m[count][0] = i;
            m[count][1] = i*i;
            count++;
        }
    }

    cout << "Число\tКвадрат числа\n\n";

    for(int i = 0; i < 5; i++){
        cout << m[i][0] << '\t' << m[i][1] << '\n';
    }
    return 0;
}