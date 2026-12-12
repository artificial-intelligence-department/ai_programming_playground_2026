#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    cout << "Обчислення сили струму в електричному ланцюзі." << endl;
    cout << "Введіть початкові дані:" << endl;

    // Критерій 2: дійсна змінна, напруга U і опір R, достатньо звичайної точності float
    float U, R;
    cout << "Напруга (вольт) > ";
    cin >> U;

    // Критерій 8: do while цикл, повторюємо запит опору, поки R дорівнює нулю
    do {
        cout << "Опір (Ом) > ";
        cin >> R;
        if (R == 0) {
            cout << "Опір не може бути нульовим, спробуйте ще раз." << endl;
        }
    } while (R == 0);

    float I = U / R;
    cout << fixed << setprecision(3);
    cout << "Сила струму: " << I << " Ампер." << endl << endl;

    cout << "Обчислення різниці добутків (a*b) і (c*d)." << endl;
    // Критерій 6: одновимірний масив, зберігає чотири введені числа a, b, c, d
    double v[4];
    cout << "Введіть a, b, c, d:" << endl;
    for (int i = 0; i < 4; i++) {
        cin >> v[i];
    }

    double diff = v[0] * v[1] - v[2] * v[3];
    cout << setprecision(10);
    cout << "(a*b) - (c*d) = " << diff << endl;
    return 0;
}
