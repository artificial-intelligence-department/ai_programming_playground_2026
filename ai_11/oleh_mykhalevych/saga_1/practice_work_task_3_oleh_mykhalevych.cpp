#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Критерій: вказівники - передача адреси змінної areaPtr для запису обчисленої площі трикутника
void computeTriangleArea(double side1, double side2, double angleDeg, double* areaPtr) {
    const double PI = acos(-1.0);
    double angleRad = angleDeg * PI / 180.0;
    *areaPtr = 0.5 * side1 * side2 * sin(angleRad);
}

int main() {
    cout << "=== Частина 1: Обчислення площі трикутника за двома сторонами і кутом між ними ===" << endl;
    double side1, side2, angleDeg;

    // Критерій: do while цикл - перевірка коректності введених сторін та кута перед обчисленням
    do {
        cout << "Введіть (через пропуск) довжини двох сторін (см) трикутника > ";
        cin >> side1 >> side2;
        cout << "Введіть величину кута між сторонами трикутника (градуси) > ";
        cin >> angleDeg;
        if (side1 <= 0 || side2 <= 0 || angleDeg <= 0 || angleDeg >= 180) {
            cout << "Помилка: сторони мають бути > 0, а кут в межах (0; 180). Спробуйте ще раз." << endl;
        }
    } while (side1 <= 0 || side2 <= 0 || angleDeg <= 0 || angleDeg >= 180);

    double area = 0.0;
    computeTriangleArea(side1, side2, angleDeg, &area);
    cout << fixed << setprecision(2);
    cout << "Площа трикутника: " << area << " кв.см." << endl;

    cout << "\n=== Частина 2: Визначення кількості болтів в ящику (H * B * S) м^3 ===" << endl;
    double H, B, S;
    cout << "Введіть розміри ящика H, B, S в метрах (через пропуск) > ";
    cin >> H >> B >> S;

    if (H > 0 && B > 0 && S > 0) {
        double volumeCm3 = H * B * S * 1000000.0;
        long long boltsCount = static_cast<long long>(volumeCm3 / 2.0);
        cout << "Об'єм ящика: " << volumeCm3 << " куб.см." << endl;
        cout << "Кількість болтів (по 2 куб.см кожен): " << boltsCount << endl;
    } else {
        cout << "Помилка: розміри ящика повинні бути додатними." << endl;
    }

    return 0;
}
