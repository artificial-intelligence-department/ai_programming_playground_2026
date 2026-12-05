#include <iostream>

using namespace std;

const int MAX_COUNT = 1000;

// Рекурсивна функція — сума перших n елементів: sum(n) = arr[n-1] + sum(n-1), база рекурсії n == 0
double sumRecursive(double arr[], int n){
    if (n == 0){
        return 0;
    }
    return arr[n - 1] + sumRecursive(arr, n - 1);
}

int main(){

    int n = 0;
    // Оператори введення та виведення даних (cin, cout) — запит кількості чисел і самих чисел, виведення середнього
    cout << "Введіть кількість чисел n (1.." << MAX_COUNT << ") > ";
    cin >> n;

    while (n < 1 || n > MAX_COUNT){
        cout << "Помилка: n має бути від 1 до " << MAX_COUNT << " > ";
        cin >> n;
    }

    double* numbers = new double[n];

    for (int i = 0; i < n; i++){
        cout << "Число " << i + 1 << " > ";
        cin >> numbers[i];
    }

    double average = sumRecursive(numbers, n) / n;

    cout << "Середнє арифметичне: " << average << endl;

    delete[] numbers;
    return 0;
}