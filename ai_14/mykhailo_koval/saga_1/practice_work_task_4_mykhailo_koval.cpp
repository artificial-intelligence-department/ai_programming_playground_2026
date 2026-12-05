#include <iostream>

using namespace std;

const int NUMBER = 5; //4.в коді використана як мінімум одна цілочисельна константа оскільки чисел завжди 5

int main(){
    float a1, a2, a3, a4, a5;
    cout << "Введіть 5 дробових чисел a1 - a5 по порядку: ";
    cin >> a1 >> a2 >> a3 >> a4 >> a5;

    float sum = a1 + a2 + a3 + a4 + a5;
    float avg = sum / NUMBER; //2.в коді використано дійсні змінні float
    cout << "Середнє арифметичне цих 5 чисел: " << avg;

    return 0;
}