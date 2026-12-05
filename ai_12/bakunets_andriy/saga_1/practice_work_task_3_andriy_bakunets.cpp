#include <iostream>
#include <cstdio>

using namespace std;

int main() {

    double l = 0;

    double vnkm = 0;

    double cltr = 0;

    cout << "Обчислення вартості поїздки на дачу і назад." << endl;
    cout << "Введіть початкові дані: " << endl;

    cout << "Відстань до дачі (км): ";

    while (!(cin >> l) || l < 0 ) {                       // Критерій 9 - в коді використаний while цикл, для правильного вводу
        cout << "Помилка! Введіть невід'ємне число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');

    cout << "Витрата бензину (літрів на 100 км пробігу): ";

    while (!(cin >> vnkm) || vnkm < 0 ) {
        cout << "Помилка! Введіть невід'ємне число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');

    cout << "Ціна літра бензину (грн.): ";

    while (!(cin >> cltr) || cltr < 0 ) {
        cout << "Помилка! Введіть невід'ємне число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');

    double cost = (l * vnkm / 100) * cltr * 2;

    cost = cost + 0.0000001;

    printf("Поїздка на дачу і назад обійдеться в %.2f грн.\n", cost);



    cout << endl << endl;
    cout << "----------------------------------------" << endl;
    cout << endl << endl;
    cout << "Частина 2" << endl;
    cout << "Обчислення струму по відомим напрузі та опору." << endl;

    float u = 0;                                                            // Критерій 2 - в коді використана як мінімум одна дійсна змінна, для не цілих чисел
    float r = 0;
    float i = 0;

    cout << "Введіть початкові дані: " << endl;
    cout << "Напруга (В): ";
    while (!(cin >> u)) {
        cout << "Помилка! Введіть число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');

    cout << "Опір (Ом): ";
    while (!(cin >> r) || r <= 0 ) {
        cout << "Помилка! Введіть додатне число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');

    i = u / r;

    printf("Струм в колі дорівнює %.5f А.\n", i);

    return 0;
}