#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// 16. Використав свою структуру даних Triangle, щоб об'єднати сторони і кут трикутника в один об'єкт
struct Triangle {
    double a;
    double b;
    double angle;
};

// 13. Використав параметри та аргументи функції, щоб передавати змінні за посиланням
void enterNum(double &a) {
    // 8. Використав цикл do while для повторного запиту числа при помилці введення
    do {
        // 11. Використав continue, щоб пропустити решту ітерації при помилці потоку, та break для виходу при коректному числі
        if (!(cin >> a)) {
            cout << "Введіть число > 0: ";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        if (a > 0) {
            break;
        }
        cout << "Введіть число > 0: ";
    } while (true);
}

int main() {
    cout << "Задача 1: Обчислення площі трикутника.\n";
    Triangle tr = Triangle{};
    cout << "Введіть (через пропуск) довжини двох сторін (см) трикутника: ";
    enterNum(tr.a);
    enterNum(tr.b);
    cin.ignore(10000, '\n');

    cout << "\nВведіть величину кута між сторонами трикутника: ";
    if (!(cin >> tr.angle) || tr.angle <= 0 || tr.angle >= 180) {
        cout << "Введіть число > 0 та < 180";
        return 1;
    }
    cout << "\nПлоща трикутника: " << 0.5 * tr.a * tr.b * sin(tr.angle * M_PI / 180) << " кв.см.\n\n";

 cout << "Задача 2: Визначення числа болтів в ящику.\n";
    cout << "Введіть H, B, S (у метрах): ";
    // 6. Використав одновимірний масив, щоб зберігати три розміри ящика в одній змінній
    double M[3];
    for (int i = 0; i < 3; ++i) {
        enterNum(M[i]);
    }

    cout << "\nЧисло болтів в ящику: " << fixed << setprecision(0) << (100 * M[0] * 100 * M[1] * 100 * M[2]) / 2 << "\n";

    return 0;
}