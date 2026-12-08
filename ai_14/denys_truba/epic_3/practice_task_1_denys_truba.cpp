/* 
Аналізатор місячного бюджету 
Труба Денис 
Ші-14 
 */

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const int MAX_DAYS = 31;

// Прототипи функцій
void showSpending(const double spending[], int n);
void findMinMax(const double spending[], int n, double& minVal, double& maxVal);
double calcTotalRecursive(const double spending[], int n);
void showStatistics(const double spending[], int n, double budget);
void showOverLimitDays(const double spending[], int n, double limit = 1000.0);
void showTopThreeDays(const double spending[], int n);

// Допоміжна функція для очищення потоку після помилки вводу
void clearInputStream() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int main() {
    double budget = 0.0;
    int n = 0;
    double spending[MAX_DAYS] = {0.0};

    // 1. Ввід та валідація бюджету
    do {
        cout << "Бюджет на місяць (грн): ";
        if (!(cin >> budget) || budget <= 0) {
            clearInputStream();
            cout << "Помилка: бюджет має бути додатним числом.\n";
            budget = -1.0;
        }
    } while (budget <= 0);

    // 2. Ввід та валідація кількості днів (не довше одного місяця)
    do {
        cout << "Кількість днів обліку (1-" << MAX_DAYS << "): ";
        if (!(cin >> n) || n < 1 || n > MAX_DAYS) {
            clearInputStream();
            cout << "Помилка: введіть ціле число від 1 до " << MAX_DAYS << ".\n";
            n = 0;
        }
    } while (n < 1 || n > MAX_DAYS);

    // 3. Ввід та валідація витрат по днях
    cout << "Витрати по днях (грн, " << n << " чисел): ";
    for (int i = 0; i < n; i++) {
        while (!(cin >> spending[i]) || spending[i] < 0) {
            clearInputStream();
            cout << "Помилка у значенні для дня " << (i + 1)
                 << ". Введіть невід'ємне число: ";
        }
    }

    cout << fixed << setprecision(2);

    int choice = -1;
    do {
    menu:
        cout << "\n========= МЕНЮ =========\n"
             << "1. Показати витрати по днях\n"
             << "2. Статистика витрат\n"
             << "3. Дні з перевищенням денного ліміту\n"
             << "4. Три найдорожчі дні\n"
             << "0. Вийти\n"
             << "Ваш вибір: ";

        if (!(cin >> choice)) {
            clearInputStream();
            cout << "Помилка: введіть ціле число від 0 до 4.\n";
            goto menu;
        }

        if (choice < 0 || choice > 4) {
            cout << "Помилка: пункту " << choice << " не існує.\n";
            goto menu;
        }

        cout << "\n";
        switch (choice) {
            case 1:
                showSpending(spending, n);
                break;

            case 2:
                showStatistics(spending, n, budget);
                break;

            case 3: {
                double userLimit = -1.0;
                do {
                    cout << "Денний ліміт (грн, 0 = за замовчуванням): ";
                    if (!(cin >> userLimit) || userLimit < 0) {
                        clearInputStream();
                        cout << "Помилка: ліміт не може бути від'ємним.\n";
                        userLimit = -1.0;
                    }
                } while (userLimit < 0);

                if (userLimit == 0.0) {
                    showOverLimitDays(spending, n); // використання параметра за замовчуванням (1000 грн)
                } else {
                    showOverLimitDays(spending, n, userLimit);
                }
                break;
            }

            case 4:
                showTopThreeDays(spending, n);
                break;

            case 0:
                cout << "Роботу завершено.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}

// Пункт 1: вивід таблиці витрат циклом for
void showSpending(const double spending[], int n) {
    cout << setw(4) << "День" << setw(17) << "Витрати, грн" << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(4) << (i + 1) << setw(17) << spending[i] << "\n";
    }
}

// Пошук мінімуму та максимуму через параметри-посилання
void findMinMax(const double spending[], int n, double& minVal, double& maxVal) {
    minVal = spending[0];
    maxVal = spending[0];
    for (int i = 1; i < n; i++) {
        if (spending[i] < minVal) minVal = spending[i];
        if (spending[i] > maxVal) maxVal = spending[i];
    }
}

// Рекурсивне обчислення сумарних витрат (без циклу)
double calcTotalRecursive(const double spending[], int n) {
    if (n <= 0) {
        return 0.0;
    }
    return spending[n - 1] + calcTotalRecursive(spending, n - 1);
}

// Пункт 2: статистика витрат
void showStatistics(const double spending[], int n, double budget) {
    double minVal = 0.0, maxVal = 0.0;
    findMinMax(spending, n, minVal, maxVal);

    double total = calcTotalRecursive(spending, n);
    double balance = budget - total;

    // Середні витрати за дні з покупками (пропуск нулів через continue)
    double purchaseSum = 0.0;
    int purchaseDays = 0;
    for (int i = 0; i < n; i++) {
        if (spending[i] == 0.0) {
            continue;
        }
        purchaseSum += spending[i];
        purchaseDays++;
    }
    double avgPurchase = (purchaseDays > 0) ? (purchaseSum / purchaseDays) : 0.0;

    cout << "Мінімальні витрати за день:    " << setw(10) << minVal << " грн\n";
    cout << "Максимальні витрати за день:   " << setw(10) << maxVal << " грн\n";
    cout << "Сумарні витрати:               " << setw(10) << total << " грн\n";

    if (balance < 0) {
        cout << "Перевитрата понад бюджет:      " << setw(10) << fabs(balance) << " грн\n";
    } else {
        cout << "Залишок бюджету:               " << setw(10) << balance << " грн\n";
    }

    cout << "Днів з покупками:              " << setw(10) << purchaseDays << "\n";
    cout << "Середні витрати за такий день: " << setw(10) << avgPurchase << " грн\n";

    // Пошук дня вичерпання бюджету через while та break
    double accumulated = 0.0;
    int dayIndex = 0;
    int exhaustedDay = -1;

    while (dayIndex < n) {
        accumulated += spending[dayIndex];
        if (accumulated > budget) {
            exhaustedDay = dayIndex + 1;
            break;
        }
        dayIndex++;
    }

    if (exhaustedDay != -1) {
        cout << "Бюджет вичерпано на дні " << exhaustedDay
             << ", накопичено " << accumulated << " грн.\n";
    } else {
        cout << "Бюджету вистачило на всі дні, залишок: "
             << (budget - accumulated) << " грн.\n";
    }
}

// Пункт 3: дні з перевищенням денного ліміту (параметр за замовчуванням = 1000.0)
void showOverLimitDays(const double spending[], int n, double limit) {
    cout << "Ліміт: " << limit << " грн\n";
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (spending[i] > limit) {
            cout << "  день " << (i + 1) << ": " << spending[i] << " грн\n";
            count++;
        }
    }
    cout << "Разом днів з перевищенням: " << count << "\n";
}

// Пункт 4: три найдорожчі дні (сортування копії вкладеними циклами)
void showTopThreeDays(const double spending[], int n) {
    double copy[MAX_DAYS];
    for (int i = 0; i < n; i++) {
        copy[i] = spending[i];
    }

    // Сортування бульбашкою за спаданням без <algorithm>
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (copy[j] < copy[j + 1]) {
                double temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }

    int topCount = (n < 3) ? n : 3;
    cout << "Топ-" << topCount << " витрат: ";
    for (int i = 0; i < topCount; i++) {
        cout << copy[i];
        if (i < topCount - 1) {
            cout << ", ";
        }
    }
    cout << " грн\n";
}