#include <iostream>
using namespace std;

//13. В коді використано параметри та аргументи функції для передавання параметра x у функцію f для обчислення підінтегрального виразу
double f(double x) {
    return (5*x*x - x + 2);
}

int main() {
    double a, b;
    int n;
    cout << "Обчислення інтеграла функції f(x) = 5x^2 - x + 2 методом прямокутників." << endl;
    //8. В коді використаний цикл do while для повторного запиту даних у разі некоректного введення
    do {
        if(cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cout << "Введіть нижню межу (a), верхню межу (b) та кількість кроків (a<b, n > 0): ";
        cin >> a >> b >> n;

        if (cin.fail() || n <= 0 || a >= b) {
            cout << "Помилка: a має бути меншим за b, а n — додатним цілим числом. Спробуйте ще раз." << endl;
        }
    } while(cin.fail() || n <= 0 || a >= b);

    double h=(b-a)/n;
    double sum=0.0;
    for (int i=0; i<n; i++) {
        double x=a + i*h;
        sum+=f(x);
    }
    double integral=sum*h;
    cout << "Наближене значення інтеграла: " << integral << endl;
    return 0;
}