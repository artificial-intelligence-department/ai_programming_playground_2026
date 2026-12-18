/*
    Аналізатор надійності пароля
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
using namespace std;

int main()
{
     // Вхідні дані: довжина пароля та наявність типів символів (y/n)
    int password_length;
    char isDigit , isUpper , isSpecial;

     // Зчитуємо дані від користувача
    cout << "Введіть довжину паролю: ";
    cin >> password_length;
    cout << endl << "Чи є цифри? (y/n): ";
    cin >> isDigit;
    cout << endl << "Чи є великі літери? (y/n): ";
    cin >> isUpper;
    cout << endl << "Чи є спеціальні символи? (y/n): ";
    cin >> isSpecial;
    cout << endl;

    // Перевірка вводу
    if(password_length < 1 || password_length > 64 || cin.fail())
    {
        cout << "Введіть дійсне значення " << endl;
        return 1;
    }
    if(isDigit != 'y' && isDigit != 'n')
    {
        cout << "Введіть дійсне значення " << endl;
        return 1;
    }
    if(isUpper != 'y' && isUpper != 'n')
    {
        cout << "Введіть дійсне значення " << endl;
        return 1;
    }
    if(isSpecial != 'y' && isSpecial != 'n')
    {
        cout << "Введіть дійсне значення " << endl;
        return 1;
    }

    // Мінімальні вимоги
    bool minReq;
    if(password_length >= 8 && ((isDigit == 'y' && isUpper == 'y') || (isDigit == 'y' && isSpecial == 'y') || (isUpper == 'y' && isSpecial == 'y')))
    {
        minReq = true;
    }
    else
    {
        minReq = false;
    }

    if(minReq == true)
    {
        cout << "Мінімальні вимоги: ПРОЙДЕНО " << endl;
    }
    else
    {
        cout << "Мінімальні вимоги: НЕ ПРОЙДЕНО " << endl;
    }

    // Визначаємо рівень надійності
    int lvl;
    if(password_length < 6)
    {
        lvl = 1;
    }
    else if(password_length < 8 || ((isDigit == 'n') && (isUpper == 'n') && (isSpecial == 'n')))
    {
        lvl = 2;
    }
    else if(((isDigit == 'y') && (isUpper == 'n') && (isSpecial == 'n')) || ((isDigit == 'n') && (isUpper == 'y') && (isSpecial == 'n')) 
    || ((isDigit == 'n') && (isUpper == 'n') && (isSpecial == 'y')))
    {
        lvl = 3;
    }
    else if(password_length >= 12 && (isDigit == 'y') && (isUpper == 'y') && (isSpecial == 'y'))
    {
        lvl = 5;
    }
    else 
    {
        lvl = 4;
    }

    // Виводимо рівень і рекомендацію залежно від lvl
    switch(lvl)
    {
        case 1:
            cout << "Рівень надійності: " << lvl << " - Дуже слабкий " << endl;
            cout << "Рекомендація: " << "Пароль надто короткий. Мінімум 8 символів. " << endl << endl;
            break;
        case 2:
            cout << "Рівень надійності: " << lvl << " - Слабкий " << endl;
            cout << "Рекомендація: " << "Збільште довжину до 8+ символів і додайте цифри, великі літери або спеціальні символи. " << endl << endl;
            break;
        case 3:
            cout << "Рівень надійності: " << lvl << " - Середній " << endl;
            cout << "Рекомендація: " << "Додайте ще один тип символів або збільште довжину до 12. " << endl << endl;
            break;
        case 4:
            cout << "Рівень надійності: " << lvl << " - Надійний " << endl;
            cout << "Рекомендація: " << "Хороший пароль. Для максимуму 12+ символів і всі три типи символів. " << endl << endl;
            break;
        case 5:
            cout << "Рівень надійності: " << lvl << " - Дуже надійний " << endl;
            cout << "Рекомендація: " << "Відмінно. Змінювати нічого не потрібно. " << endl << endl;
            break;
    }
    // Попередження
    if (isDigit == 'n' && isSpecial == 'n')
    {
        cout << "Попередження: пароль тільки з літер підбирається швидше." << endl << endl;
    }

    return 0;
}