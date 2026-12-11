//variant 8
#include <iostream>
using namespace std;

// Умова 12: рекурсивна функція — обчислює суму ряду 1 + 1/2 + ... + 1/n рекурсивним викликом самої себе
double sumRecursive(int n, int i = 1){
    if (i > n){
        return 0.0;
    }
    return 1.0 / i + sumRecursive(n, i + 1);
}
int main(){
    // Умова 1: цілочисельна змінна — зберігає введену кількість членів ряду n
    int n = 0;
    // Умова 15: оператори виведення та введення даних — запит і зчитування значення n з клавіатури
    cout << "Введіть кількість членів ряду n > ";
    cin >> n;
    // Умова 9: while цикл — перевіряє коректність введеного n, поки воно менше за 1
    while (n < 1){
        cout << "Помилка: n має бути >= 1. Повторіть введення > ";
        cin >> n;
    }
    int i = 1;
    double sumWhile = 0;
    while (i <= n){
        sumWhile += 1.0 / i;
        i++;
    }
    int j = 1;
    double sumDoWhile = 0;
    do {
        sumDoWhile += 1.0 / j;
        j++;
    } while (j <= n);
    double sumRec = sumRecursive(n);
    cout << "while: " << sumWhile << endl;
    cout << "do-while: " << sumDoWhile << endl;
    cout << "recursive: " << sumRec << endl;
    return 0;
}