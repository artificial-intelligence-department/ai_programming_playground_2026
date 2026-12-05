#include <iostream>

using namespace std;

const int NUMBER = 5; //4.в коді використана як мінімум одна цілочисельна константа оскільки чисел завжди 5

int main(){
    double a1, a2, a3, a4, a5;
    cout << "Введіть 5 дробових чисел a1 - a5 по порядку: ";
    cin >> a1 >> a2 >> a3 >> a4 >> a5;

    double sum = a1 + a2 + a3 + a4 + a5;
    double avg = sum / NUMBER; //3.в коді використана як мінімум одна дійсний з подвійною точністю змінна
    cout << "Середнє арифметичне цих 5 чисел: " << avg;

    return 0;
}