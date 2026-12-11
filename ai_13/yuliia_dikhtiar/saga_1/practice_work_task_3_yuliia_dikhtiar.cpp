#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    // Оператори виведення та введення даних (cout, cin) — для діалогу з користувачем і зчитування розмірів фігур
    cout << "Обчислення об'єму куба." << endl;

    double edge = 0.0;
    // Цикл do-while — для повторного запиту довжини ребра, доки не буде введено додатне число
    do {
        cout << "Введіть довжину ребра (см) і натисніть клавішу <Enter>" << endl;
        cout << "> ";
        cin >> edge;

        if (cin.fail() || edge <= 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: довжина ребра має бути додатним числом." << endl;
            edge = 0.0;
        }
    } while (edge <= 0);

    double volume = edge * edge * edge;
    cout << fixed << setprecision(2);
    cout << "Об'єм куба: " << volume << " куб.см." << endl;

    cout << endl << "Обчислення площі трапеції." << endl;

    // Дійсна змінна (float) — для зберігання довжин основ, висоти та площі трапеції
    float a = 0.0f;
    float b = 0.0f;
    float h = 0.0f;

    do {
        cout << "Введіть основи a, b та висоту h (см) > ";
        cin >> a >> b >> h;

        if (cin.fail() || a <= 0 || b <= 0 || h <= 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: усі розміри трапеції мають бути додатними числами." << endl;
            a = 0.0f;
            b = 0.0f;
            h = 0.0f;
        }
    } while (a <= 0 || b <= 0 || h <= 0);

    float area = (a + b) / 2.0f * h;
    cout << "Площа трапеції: " << area << " кв.см." << endl;

    return 0;
}
