#include <iostream>
#include <string>

using namespace std;

int main() {
    // Змінні для вхідних даних
    int length;             // довжина пароля
    char digitsAnswer;      // відповідь: чи є цифри (y/n)
    char upperAnswer;       // відповідь: чи є великі літери (y/n)
    char specialAnswer;     // відповідь: чи є спеціальні символи (y/n)

    // Ввід і валідація довжини
    cout << "Довжина пароля: ";
    cin >> length;

    // Якщо довжина поза межами 1..64 - помилка
    if (length < 1 || length > 64) {
        cout << "Помилка: довжина мусить бути від 1 до 64." << endl;
        return 0; // завершуємо роботу програми
    }

    // Ввід і валідація відповідей y/n
    cout << "Чи є цифри (y/n): ";
    cin >> digitsAnswer;
    if (digitsAnswer != 'y' && digitsAnswer != 'n') {
        cout << "Помилка: введіть y або n." << endl;
        return 0;
    }

    cout << "Чи є великі літери (y/n): ";
    cin >> upperAnswer;
    if (upperAnswer != 'y' && upperAnswer != 'n') {
        cout << "Помилка: введіть y або n." << endl;
        return 0;
    }

    cout << "Чи є спеціальні символи (y/n): ";
    cin >> specialAnswer;
    if (specialAnswer != 'y' && specialAnswer != 'n') {
        cout << "Помилка: введіть y або n." << endl;
        return 0;
    }

    // Перетворення відповідей у bool
    bool hasDigits = (digitsAnswer == 'y');
    bool hasUpper = (upperAnswer == 'y');
    bool hasSpecial = (specialAnswer == 'y');

    // Підрахунок кількості типів символів (0..3)
    int types = 0;
    if (hasDigits) {
        types++;
    }
    if (hasUpper) {
        types++;
    }
    if (hasSpecial) {
        types++;
    }

    // Мінімальні вимоги (if else)
    // Довжина не менше 8 І типів символів не менше 2
    bool passed;
    if (length >= 8 && types >= 2) {
        passed = true;
    } else {
        passed = false;
    }

    // Рівень надійності (if, else if)
    // Умови перевіряються зверху вниз, перша що спрацювала - визначає рівень
    int level;
    string levelName;
    if (length < 6) {
        level = 1;
        levelName = "Дуже слабкий";
    } else if (length < 8 || types == 0) { // АБО
        level = 2;
        levelName = "Слабкий";
    } else if (types == 1) {
        level = 3;
        levelName = "Середній";
    } else if (length >= 12 && types == 3) { // І
        level = 5;
        levelName = "Дуже надійний";
    } else {
        level = 4;
        levelName = "Надійний";
    }

    // Вивід результатів
    cout << endl;
    cout << "Мінімальні вимоги: ";
    if (passed) {
        cout << "ПРОЙДЕНО" << endl;
    } else {
        cout << "НЕ ПРОЙДЕНО" << endl;
    }

    cout << "Рівень надійності: " << level << " - " << levelName << endl;

    // (switch case)
    // switch працює з цілим числом, тому використовуємо level
    cout << "Рекомендація: ";
    switch (level) {
        case 1:
            cout << "Пароль надто короткий. Мінімум 8 символів." << endl;
            break;
        case 2:
            cout << "Збільште довжину до 8+ символів і додайте цифри, "
                 << "великі літери або спеціальні символи." << endl;
            break;
        case 3:
            cout << "Додайте ще один тип символів або збільште довжину до 12." << endl;
            break;
        case 4:
            cout << "Хороший пароль. Для максимуму 12+ символів і всі три типи символів." << endl;
            break;
        case 5:
            cout << "Відмінно. Змінювати нічого не потрібно." << endl;
            break;
        default:
            cout << "Невідомий рівень надійності." << endl;
            break;
    }

    // Попередження
    // НЕ цифри І НЕ спеціальні символи = пароль тільки з літер
    if (!hasDigits && !hasSpecial) {
        cout << "Попередження: пароль тільки з літер підбирається швидше." << endl;
    }

    return 0;
}
