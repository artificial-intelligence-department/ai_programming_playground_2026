#include <iostream>
#include <cmath>
using namespace std;

const int MAX_N = 1000;

// Вимога 12: рекурсивна функція y[from] + сума решти; зупинка, коли from > to
double sumRec(double y[], int from, int to){
    if (from > to) return 0;
    return y[from] + sumRec(y, from + 1, to);
}

double trapezoid(double a, double b, int n){
    double y[MAX_N + 1]; // Вимога 6: одновимірний масив значення f(x) у вузлах
    double h = (b - a) / n;
    for (int i = 0; i <= n; i++) y[i] = sin(a + i * h);
    return h * ((y[0] + y[n]) / 2 + sumRec(y, 1, n - 1));
}

int main(){
    double a, b, prev = 0;
    cout << "Інтеграл sin(x) на [a; b]. Введіть a і b > ";
    cin >> a >> b;

    for (int n = 1; ; n *= 2) {
        if (n > MAX_N) break; // Вимога 11: break більше відрізків масив не вміщує
        double cur = trapezoid(a, b, n);
        cout << "n = " << n << "\tI = " << cur << endl;
        if (n == 1) { prev = cur; continue; } 
        if (fabs(cur - prev) < 1e-6) break;
        prev = cur;
    }
    cout << "Точне значення: " << cos(a) - cos(b) << endl;
    return 0;
}