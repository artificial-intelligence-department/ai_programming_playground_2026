/*Аналізатор місячного бюджету
Лупій Роман
ШІ-13*/

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

const int MAX_DAYS = 31;                 // максимальна кількість днів обліку

// Читає невід'ємне число. Якщо ввід некоректний - просить ввести ще раз.
// Якщо ввід закінчився (EOF) - повертає -1.
double readNonNegative() {
    double x;
    while (!(cin >> x) || x < 0) {
        if (cin.eof()) {                 // ввід закінчився - повертаємо -1
            return -1;
        }
        cin.clear();                     // скидаємо стан помилки
        cin.ignore(1000, '\n');          // викидаємо некоректний рядок
        cout << "Помилка: введіть невід'ємне число: ";
    }
    return x;
}

// Читає ціле число з діапазону [low, high]. Якщо ввід некоректний - повторює запит.
// Якщо ввід закінчився (EOF) - повертає -1.
int readInt(int low, int high) {
    int x;
    while (!(cin >> x) || x < low || x > high) {
        if (cin.eof()) {
            return -1;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка: введіть ціле число від " << low << " до " << high << ": ";
    }
    return x;
}

// Читає витрати одним рядком і перевіряє кількість та значення сум.
bool readDailySpending(double spending[], int days) {
    cin.ignore(1000, '\n');
    string line;
    while (true) {
        cout << "Витрати по днях (грн): ";
        if (!getline(cin, line)) {
            return false;
        }

        istringstream input(line);
        int entered = 0;
        bool valid = true;
        while (true) {
            input >> ws;
            if (input.eof()) break;
            double amount;
            if (!(input >> amount) || !isfinite(amount) || amount < 0 || entered >= days) {
                valid = false;
                break;
            }
            spending[entered++] = amount;
        }

        if (valid && entered == days) {
            return true;
        }
        cout << "Помилка: введіть рівно " << days
             << " сум (0 або більше), розділених пробілами." << "\n";
    }
}

// Пошук мінімуму та максимуму; результати повертаються через параметри-посилання.
void findMinimumAndMaximum(const double spending[], int days,
                           double& minimum, double& maximum) {
    minimum = maximum = spending[0];
    for (int i = 1; i < days; ++i) {
        if (spending[i] < minimum) minimum = spending[i];
        if (spending[i] > maximum) maximum = spending[i];
    }
}

// РЕКУРСІЯ: сума перших `days` елементів.
// Базовий випадок: days == 0 -> 0. Крок: останній елемент + сума решти.
double recursiveSum(const double spending[], int days) {
    if (days == 0) {
        return 0.0;
    }
    return spending[days - 1] + recursiveSum(spending, days - 1);
}

// Пункт меню 1: таблиця витрат по днях.
void showDailySpending(const double spending[], int days) {
    cout << "\nДень      Витрати, грн\n";
    for (int i = 0; i < days; ++i) {
        cout << setw(5) << (i + 1) << setw(17) << spending[i] << '\n';
    }
}

// Пункт меню 2: статистика витрат.
void showStatistics(const double spending[], int days, double budget) {
    double minimum, maximum;
    findMinimumAndMaximum(spending, days, minimum, maximum);
    const double total = recursiveSum(spending, days);
    const double balance = budget - total;

    cout << "\nМінімальні витрати за день: " << minimum << " грн\n"
         << "Максимальні витрати за день: " << maximum << " грн\n"
         << "Сумарні витрати: " << total << " грн\n";

    if (balance < 0) {
        cout << "Перевитрата понад бюджет: " << -balance << " грн\n";
    } else {
        cout << "Залишок бюджету: " << balance << " грн\n";
    }

    // Середнє рахуємо лише по днях з покупками (витрати != 0).
    int purchaseDays = 0;
    for (int i = 0; i < days; ++i) {
        if (spending[i] != 0) ++purchaseDays;
    }
    cout << "Днів з покупками: " << purchaseDays << '\n';
    if (purchaseDays > 0) {
        cout << "Середні витрати за такий день: " << total / purchaseDays << " грн\n";
    } else {
        cout << "Середні витрати за такий день: немає днів з покупками\n";
    }

    // Шукаємо день, на якому накопичені витрати вперше перевищили бюджет.
    double accumulated = 0.0;
    int exceededDay = 0;                 // 0 = бюджет не перевищено
    for (int i = 0; i < days; ++i) {
        accumulated += spending[i];
        if (accumulated > budget) {
            exceededDay = i + 1;
            break;
        }
    }
    if (exceededDay > 0) {
        cout << "Бюджет перевищено на дні " << exceededDay
             << ", накопичено " << accumulated << " грн.\n";
    } else {
        cout << "Бюджету вистачило на всі дні. Залишок: " << balance << " грн.\n";
    }
}

// Пункт меню 3: дні, у які витрати перевищили ліміт.
// Параметр за замовчуванням: якщо ліміт не передано, він дорівнює 1000 грн.
void showOverLimitDays(const double spending[], int days, double dailyLimit = 1000.0) {
    int overLimitDays = 0;
    cout << "Ліміт: " << dailyLimit << " грн\n";
    for (int i = 0; i < days; ++i) {
        if (spending[i] > dailyLimit) {
            cout << "  день " << (i + 1) << ": " << spending[i] << " грн\n";
            ++overLimitDays;
        }
    }
    cout << "Разом днів з перевищенням: " << overLimitDays << '\n';
}

// Пункт меню 4: три найбільші витрати (або менше, якщо днів менше трьох).
void showTopThree(const double spending[], int days) {
    double sorted[MAX_DAYS];
    for (int i = 0; i < days; ++i) {
        sorted[i] = spending[i];         // сортуємо копію, щоб не псувати оригінал
    }

    // Сортування за спаданням вкладеними циклами (обмін елементів).
    for (int i = 0; i < days - 1; ++i) {
        for (int j = i + 1; j < days; ++j) {
            if (sorted[j] > sorted[i]) {
                double temporary = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temporary;
            }
        }
    }

    int count = (days < 3) ? days : 3;
    cout << "\nТоп-" << count << " витрат: ";
    for (int i = 0; i < count; ++i) {
        if (i > 0) cout << ", ";
        cout << sorted[i];
    }
    cout << " грн\n";
}

int main() {
    cout << fixed << setprecision(2);    // два знаки після коми скрізь

    // ---- Введення та перевірка даних ----
    cout << "Введіть бюджет на місяць: ";
    double budget = readNonNegative();
    if (budget < 0) {
        cout << "\nВвід завершено.\n";
        return 0;
    }

    cout << "Введіть кількість днів (від 1 до " << MAX_DAYS << "): ";
    int days = readInt(1, MAX_DAYS);
    if (days < 0) {
        cout << "\nВвід завершено.\n";
        return 0;
    }

    double spending[MAX_DAYS] = {0};
    if (!readDailySpending(spending, days)) {
        cout << "\nВвід завершено.\n";
        return 0;
    }

    // ---- Меню (do-while повторює його до вибору "0") ----
    int choice;
    do {
    main_menu:                           // мітка для goto: повернення до меню після помилки
        cout << "\nМеню\n"
             << "1. Показати витрати по днях\n"
             << "2. Статистика витрат\n"
             << "3. Дні з перевищенням денного ліміту\n"
             << "4. Три найдорожчі дні\n"
             << "0. Вийти\n"
             << "Ваш вибір: ";

        if (!(cin >> choice) || choice < 0 || choice > 4) {
            if (cin.eof()) {
                cout << "\nВвід завершено.\n";
                return 0;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Неправильний пункт меню. Спробуйте ще раз.\n";
            goto main_menu;
        }

        switch (choice) {
            case 1:
                showDailySpending(spending, days);
                break;
            case 2:
                showStatistics(spending, days, budget);
                break;
            case 3: {
                cout << "Денний ліміт (грн, 0 = за замовчуванням): ";
                double limit = readNonNegative();
                if (limit < 0) {
                    cout << "\nВвід завершено.\n";
                    return 0;
                }
                if (limit == 0) {
                    showOverLimitDays(spending, days);          // ліміт за замовчуванням
                } else {
                    showOverLimitDays(spending, days, limit);   // ліміт користувача
                }
                break;
            }
            case 4:
                showTopThree(spending, days);
                break;
            case 0:
                cout << "Роботу завершено.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}