#include <iostream>
#include <cstdlib>

using namespace std;

// Цілочисельна константа: кількість точок, яку задає умова
const int POINTS_COUNT = 10;
const int QUADRANTS_COUNT = 4;

// Своя структура даних: точка площини з двома координатами
struct Point {
    double x;
    double y;
};

int getQuadrant(Point p) {
    if (p.x > 0 && p.y > 0) {
        return 1;
    } else if (p.x < 0 && p.y > 0) {
        return 2;
    } else if (p.x < 0 && p.y < 0) {
        return 3;
    } else if (p.x > 0 && p.y < 0) {
        return 4;
    }
    return 0;
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    Point points[POINTS_COUNT];
    // Одновимірний масив: лічильники точок для кожної з чотирьох чвертей
    int counts[QUADRANTS_COUNT] = {0, 0, 0, 0};

    cout << "Введіть координати " << POINTS_COUNT << " точок (x y):" << endl;
    for (int i = 0; i < POINTS_COUNT; i++) {
        cout << "Точка " << i + 1 << " > ";
        cin >> points[i].x >> points[i].y;
        if (cin.fail()) {
            cout << "Помилка: координати мають бути числами." << endl;
            return 1;
        }
    }

    for (int i = 0; i < POINTS_COUNT; i++) {
        int quadrant = getQuadrant(points[i]);
        // Оператори break і continue: точка на осі не належить жодній чверті, тому її пропускаємо
        if (quadrant == 0) {
            cout << "Точка " << i + 1 << " лежить на осі і не враховується" << endl;
            continue;
        }
        counts[quadrant - 1]++;
    }

    int maxCount = 0;
    for (int q = 0; q < QUADRANTS_COUNT; q++) {
        if (counts[q] > maxCount) {
            maxCount = counts[q];
        }
    }

    // Умовні оператори та розгалуження: окремо обробляємо випадок, коли всі точки на осях
    if (maxCount == 0) {
        cout << "Жодна точка не потрапила в чверті" << endl;
    } else {
        cout << "Найбільше точок (" << maxCount << ") у чверті: ";
        for (int q = 0; q < QUADRANTS_COUNT; q++) {
            if (counts[q] == maxCount) {
                cout << q + 1 << " ";
            }
        }
        cout << endl;
    }
    return 0;
}