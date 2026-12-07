#include <iomanip>
#include <iostream>
#include <cmath>
#include <sstream>
#include <string>
using namespace std;

// Власна структура об'єднує всі дані про поїздку.
struct Trip {
    double distance_km, fuel_per_100_km, price_per_liter;
};

// Параметр prompt задає підказку, а вказівник value — місце для запису числа.
bool readNonNegativeNumber(const string& prompt, double* value) {
    string input;
    // do while показує підказку хоча б один раз.
    do {
        cout << prompt;
        if (!(cin >> input)) return false;  // Оператор >> зчитує введення.

        istringstream parser(input);
        char extra;
        if ((parser >> *value) && !(parser >> extra) && isfinite(*value) && *value >= 0.0) {
            return true;
        }

        cout << "Некоректне значення. Введіть скінченне число не менше нуля.\n";
    } while (true);
}

int main() {
    Trip trip{};
    // Аргументи викликів — підказка й адреса відповідного поля.

    if (!readNonNegativeNumber("Відстань до дачі (км): ", &trip.distance_km)) return 1;
    if (!readNonNegativeNumber("Витрата пального (літрів на 100 км): ", &trip.fuel_per_100_km)) return 1;
    if (!readNonNegativeNumber("Ціна пального за літр: ", &trip.price_per_liter)) return 1;

    // Множимо відстань на два, щоб урахувати дорогу назад.
    const double trip_cost = 2.0 * trip.distance_km * trip.fuel_per_100_km
                           / 100.0 * trip.price_per_liter;

    double voltage;
    double resistance;
    if (!readNonNegativeNumber("Напруга (В) для додаткового обчислення сили струму: ", &voltage)) return 1;
    if (!readNonNegativeNumber("Опір (Ом): ", &resistance)) return 1;

    cout << fixed << setprecision(2)
              << "Вартість поїздки туди й назад: " << trip_cost << " грн\n";
    if (resistance == 0.0) {
        cout << "Силу струму не визначено, оскільки опір дорівнює нулю.\n";
    } else {
        cout << "Сила струму: " << voltage / resistance << " А\n";
    }
    return 0;
}