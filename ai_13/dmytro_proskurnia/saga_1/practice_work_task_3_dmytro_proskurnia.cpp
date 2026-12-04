#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

// Критерій: в коді використано свою структуру даних (Point зберігає координати вершини трикутника на площині)
struct Point {
    double x;
    double y;
};

// Критерій: в коді використано вказівники (передаємо адреси змінних hours і minutes для повернення двох результатів з функції)
void convertMinutes(int totalMinutes, int* hours, int* minutes) {
    *hours = totalMinutes / 60;
    *minutes = totalMinutes % 60;
}

double calcTriangleArea(const Point& p1, const Point& p2, const Point& p3) {
    return 0.5 * std::fabs(
        p1.x * (p2.y - p3.y) +
        p2.x * (p3.y - p1.y) +
        p3.x * (p1.y - p2.y)
    );
}

int main() {
    std::cout << "=== Частина 1: Перерахунок часового інтервалу з хвилин у години та хвилини ===\n";

    int totalMinutes = 0;
    bool validMinutes = false;
    // Критерій: в коді використаний do while цикл (повторює запит, доки користувач не введе коректне невід'ємне число хвилин)
    do {
        std::cout << "Введіть часовий інтервал (в хвилинах) > ";
        if (std::cin >> totalMinutes && totalMinutes >= 0) {
            validMinutes = true;
        } else {
            std::cout << "Помилка: введіть ціле невід'ємне число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    } while (!validMinutes);

    int hours = 0;
    int minutes = 0;
    convertMinutes(totalMinutes, &hours, &minutes);
    std::cout << totalMinutes << " хвилин - це " << hours << " год. " << minutes << " хв.\n\n";

    std::cout << "=== Частина 2: Обчислення площі трикутника за координатами його кутів ===\n";

    Point vertices[3];
    for (int i = 0; i < 3; i++) {
        while (true) {
            std::cout << "Введіть координати вершини " << (i + 1) << " (x y) > ";
            if (std::cin >> vertices[i].x >> vertices[i].y) {
                break;
            }
            std::cout << "Помилка: введіть два дійсних числа через пропуск.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    double area = calcTriangleArea(vertices[0], vertices[1], vertices[2]);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Площа трикутника: " << area << " кв. од.\n";
    if (area == 0.0) {
        std::cout << "Примітка: задані точки лежать на одній прямій (вироджений трикутник).\n";
    }

    return 0;
}
