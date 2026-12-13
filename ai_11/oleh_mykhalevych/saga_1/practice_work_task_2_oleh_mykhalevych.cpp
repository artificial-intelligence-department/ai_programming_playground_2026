#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Критерій: своя структура даних - збереження сторін та висоти ha одного трикутника
struct Triangle {
    double a;
    double b;
    double c;
    double ha;
    bool valid;
};

double calcHeightA(double a, double b, double c) {
    double p = (a + b + c) / 2.0;
    return (2.0 / a) * sqrt(p * (p - a) * (p - b) * (p - c));
}

int main() {
    // Критерій: цілочисельна константа - фіксована кількість наборів сторін за умовою задачі
    const int NUM_TRIANGLES = 5;
    // Критерій: одновимірний масив - зберігання всіх 5 трикутників для подальшого порівняння
    Triangle triangles[NUM_TRIANGLES];

    int maxIndex = -1;

    cout << "Введіть " << NUM_TRIANGLES << " наборів сторін трикутника (a b c). Введіть 0 0 0 для дострокового завершення:" << endl;

    for (int i = 0; i < NUM_TRIANGLES; i++) {
        cout << "Трикутник #" << (i + 1) << " (a b c) > ";
        cin >> triangles[i].a >> triangles[i].b >> triangles[i].c;

        // Критерій: оператори break і continue - break завершує введення при (0 0 0), continue пропускає неіснуючий трикутник
        if (triangles[i].a == 0 && triangles[i].b == 0 && triangles[i].c == 0) {
            break;
        }
        if (triangles[i].a <= 0 || triangles[i].b <= 0 || triangles[i].c <= 0 ||
            triangles[i].a + triangles[i].b <= triangles[i].c ||
            triangles[i].a + triangles[i].c <= triangles[i].b ||
            triangles[i].b + triangles[i].c <= triangles[i].a) {
            triangles[i].valid = false;
            cout << "Трикутник з такими сторонами не існує. Пропуск." << endl;
            continue;
        }

        triangles[i].valid = true;
        triangles[i].ha = calcHeightA(triangles[i].a, triangles[i].b, triangles[i].c);

        if (maxIndex == -1 || triangles[i].ha > triangles[maxIndex].ha) {
            maxIndex = i;
        }
    }

    if (maxIndex != -1) {
        cout << fixed << setprecision(4);
        cout << "\nНайбільша висота ha = " << triangles[maxIndex].ha
             << " для трикутника #" << (maxIndex + 1)
             << " зі сторонами: a = " << triangles[maxIndex].a
             << ", b = " << triangles[maxIndex].b
             << ", c = " << triangles[maxIndex].c << endl;
    } else {
        cout << "\nНе введено жодного коректного трикутника." << endl;
    }

    return 0;
}
