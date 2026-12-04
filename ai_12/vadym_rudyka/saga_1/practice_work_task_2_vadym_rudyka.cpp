#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main(){
    const int N = 5; // цілочисельна константа, кількість наборів (критерій 4)
    double hmax = -1.0;
    int nmax = 0;

    for (int i = 1; i <= N; i++){
        double a, b, c;
        cout << "Набір " << i << " (a b c): ";
        cin >> a >> b >> c;
                // умова, валідація (критерій 5)
        if (cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка: введіть три числа.\n";
            i--;
            continue;
        }

        if (a == 0 && b == 0 && c == 0) {
            cout << "Введення завершено.\n";
            break; // break виходить з циклу зразу, а continue нижче пропускає неправильний набір (критерій 11)
        }

        if (a <= 0 || b <= 0 || c <= 0 ||
            a + b <= c || a + c <= b || b + c <= a){
            cout << "Трикутник з такими сторонами не існує.\n";
            continue;
        }

        double p = (a + b + c) / 2;
        double h = 2 / a * sqrt(p * (p - a) * (p - b) * (p - c));
        cout << fixed << setprecision(4) << "h_a = " << h << endl;

        if (h > hmax) {
            hmax = h;
            nmax = i;
        }
    }

    if (nmax == 0)
        cout << "Жодного коректного трикутника не введено.\n";
    else
        cout << "Найбільша висота h_a = " << hmax
             << " у наборі №" << nmax << endl;

    return 0;
}