#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Структура об'єднує ціну одиниці товару та його кількість.
struct Product {
    double price;
    int quantity;
};

template <typename Number>
bool readNumber(Number& value) {
    string token;
    if (!(cin >> token)) {
        return false;
    }

    // Перевіряємо весь токен, щоб ціле число 2 не зчиталося з вводу 2.5.
    istringstream input(token);
    return static_cast<bool>(input >> value) && input.eof();
}

bool readProduct(const char* label, Product& item) {
    // Вказівник label дає доступ до назви товару, а посилання зберігає введені дані.
    cout << label << " (ціна в грн і кількість): ";
    return readNumber(item.price) && readNumber(item.quantity)
           && isfinite(item.price) && item.price >= 0 && item.quantity >= 0;
}

void calculatePurchase() {
    Product notebooks{}, pencils{};
    if (!readProduct("Зошити", notebooks) || !readProduct("Олівці", pencils)) {
        cout << "Помилка введення ціни або кількості.\n";
        return;
    }
    const double total = notebooks.price * notebooks.quantity
                         + pencils.price * pencils.quantity;
    if (isfinite(total)) {
        cout << "Вартість покупки: " << total << " грн.\n";
    } else {
        cout << "Вартість поза діапазоном обчислення.\n";
    }
}

void calculateCylinder() {
    double outerRadius, innerRadius, height;
    cout << "Зовнішній радіус, радіус отвору й висота (см): ";
    if (!readNumber(outerRadius) || !readNumber(innerRadius) || !readNumber(height)
        || !isfinite(outerRadius) || !isfinite(innerRadius) || !isfinite(height)
        || innerRadius <= 0 || outerRadius <= innerRadius || height <= 0) {
        cout << "Потрібні скінченні значення 0 < r2 < r1 і h > 0.\n";
        return;
    }

    const double pi = acos(-1.0);
    // Розкладаємо різницю квадратів на множники, щоб точніше
    // обчислити об'єм для близьких радіусів.
    const double volume = pi * height * (outerRadius - innerRadius)
                          * (outerRadius + innerRadius);
    if (isfinite(volume)) {
        cout << "Об'єм порожнистого циліндра: " << volume << " куб. см.\n";
    } else {
        cout << "Об'єм поза діапазоном обчислення.\n";
    }
}

int main() {
    cout << "1 — вартість покупки\n2 — об'єм порожнистого циліндра\nВибір: ";
    int choice;
    if (!readNumber(choice)) {
        cout << "Введіть цілий номер пункту.\n";
        return 1;
    }
    cout << fixed << setprecision(2);

    // break завершує вибрану гілку switch після одного розрахунку.
    switch (choice) {
        case 1: calculatePurchase(); break;
        case 2: calculateCylinder(); break;
        default: cout << "Невідомий пункт меню.\n"; break;
    }
}
