#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    // Критерій 2: float для збереження дробових значень.
    float length, width, height, area;
    float kilometers, versts;

    cout << "Обчислення площі поверхні паралелепіпеда" << endl;
    cout << "Введіть початкові дані:" << endl;

    // Критерій 15: введення початкових даних та виведення результатів.
    cout << "Довжина (см) > ";
    cin >> length;

    cout << "Ширина (см) > ";
    cin >> width;

    cout << "Висота (см) > ";
    cin >> height;

    area = 2 * (length * width + length * height + width * height);
    cout << fixed << setprecision(2) << "Площа поверхні: " << area << " кв.см." << endl;

    cout << "\nПереведення кілометрів у версти" << endl;

    cout << "Введіть відстань (км) > ";
    cin >> kilometers;

    versts = kilometers * 1000 / 1066.8;

    cout << "Відстань: " << versts << " версти" << endl;

    return 0;
}