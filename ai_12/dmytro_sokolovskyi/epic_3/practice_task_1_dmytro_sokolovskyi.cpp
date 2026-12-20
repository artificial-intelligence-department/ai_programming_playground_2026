/*
    Аналізатор місячного бюджету
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

//мінімальні й максимальні витрати
void findMinMax(double spending[] , int n , double &min , double &max)
{
    min = spending[0];
    max = spending[0];
    for(int i = 1; i < n; i++)
    {
        if(spending[i] < min)
            min = spending[i];
        if(spending[i] > max)
            max = spending[i];
    }
}

//сума витрат
double sumRecursive(double spending[], int n)
{
    if (n == 0) 
    {
        return 0;
    }
    return spending[n - 1] + sumRecursive(spending, n - 1);
}

// Пункт 1
void showSpending(double spending[] , int n)
{
    cout << "День   Витрати, грн" << endl;
    for(int i = 0; i < n; i++)
    {
         cout << left << setw(4) << i + 1 << "   ";
         cout << right << setw(12) << spending[i] << endl;
    }
}

// Пункт 2:
void costStatistics(double spending[] , int n , double budget)
{
    double min , max;
    findMinMax(spending , n , min , max );
    cout << "Мінімальні витрати за день: " << min << " грн" << endl;
    cout << "Максимальні витрати за день: " << max << " грн" << endl;

    double sum = sumRecursive(spending , n);
    cout << "Сумарні витрати: " << sum << " грн" << endl;

    double rest = budget - sum;
    if(rest < 0)
    {
        cout << "Перевитрата понад бюджет: " << fabs(rest) << " грн" << endl;
    }
    else
    {
        cout << "Залишок бюджету: " << rest << " грн" << endl;
    }

    double purchSum = 0;
    int countDay = 0;
    for(int i = 0; i < n; i++)
    {
        if(spending[i] == 0)
        {
            continue;
        }

        purchSum += spending[i];
        countDay++;
    }
    cout << "Днів з покупками: " << countDay << endl;
    if (countDay > 0) 
    {
        cout << "Середні витрати за такий день: " << purchSum / countDay << " грн" << endl;
    } 
    else
    {
        cout << "Покупок не було, середнє порахувати неможливо." << endl;
    }

    double acc = 0;
    int day = 0;
    int i = 0;
    while(i < n)
    {
        acc += spending[i];
        if(acc > budget)
        {
            day = i + 1;
            break;
        }
        i++;
    }
    if(day > 0)
    {
         cout << "Бюджет вичерпано на дні " << day << ", накопичено " << acc << " грн" << endl;
    }
    else 
    {
         cout << "Бюджету вистачило на всі дні. Залишок: " << budget - acc << " грн" << endl;
    }
}

// Пункт 3
void daysLimit(double spending[] , int n , const double limit = 1000)
{
    cout << "Ліміт: " << limit << " грн" << endl;
    int count = 0;
    for(int i = 0; i < n; i++)
    {
        if(spending[i] > limit)
        {
             cout << "день " << i + 1 << ": " << spending[i] << " грн" << endl;
             count++;
        }
    }
     cout << "К-сть днів з перевищенням ліміту: " << count << endl;
}

// Пункт 4
void max3(double spending[] , int n)
{
    double spendingCopy[31];
    for (int i = 0; i < n; i++) 
    {
        spendingCopy[i] = spending[i];
    }
    for (int i = 0; i < n - 1; i++) 
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (spendingCopy[j] < spendingCopy[j + 1])
            {
                double temp = spendingCopy[j];
                spendingCopy[j] = spendingCopy[j + 1];
                spendingCopy[j + 1] = temp;
            }
        }
    }
    int count = 3;
    if(n < 3)
    {
        count = n;
    }
    cout << "Топ-" << count << " витрат: ";
    for (int i = 0; i < count; i++) 
    {
        cout << spendingCopy[i];
        if (i < count - 1) {
            cout << ", ";
        }
    }
    cout << " грн" << endl;
}   

int main()
{
    cout << fixed << setprecision(2);
    double budget;
    int N;
    const int maxDays = 31;
    double spending[maxDays];
    cout << "Бюджет на місяць (грн): ";
    while (!(cin >> budget) || budget <= 0) 
    {
        cout << "Помилка! Введіть невід'ємне число: ";
        cin.clear();
        cin.ignore(12345, '\n');
    }
    cout << endl << "К-сть днів обліку: ";
    while (!(cin >> N) || N < 1 || N > maxDays)
    {
        cout << "Помилка! Кількість днів має бути від 1 до 31: ";
        cin.clear();
        cin.ignore(12345, '\n');
    }
    cout << endl << "Витрати по днях (грн): " << endl;
    for (int i = 0; i < N; i++) 
    {
        cout << "Введіть витрати за день " << i + 1 << ": ";
        while (!(cin >> spending[i]) || spending[i] < 0) 
        {
            cout << "Помилка! Введіть невід'ємне число: ";
            cin.clear();
            cin.ignore(12345, '\n');
        }
    }
    int choice;
    do
    {
    menu:
        cout << endl;
        cout << "===== МЕНЮ =====" << endl;
        cout << "1 - Показати витрати по днях" << endl;
        cout << "2 - Статистика витрат" << endl;
        cout << "3 - Дні з перевищенням денного ліміту" << endl;
        cout << "4 - Три найдорожчі дні" << endl;
        cout << "0 - Вийти" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;
        cout << endl << endl;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(12345, '\n');
            cout << "Помилка: введіть число від 0 до 4." << endl;
            goto menu;
        }

        switch(choice)
        {
            case 1:
                showSpending(spending , N);
                break;
            case 2:
                costStatistics(spending, N, budget);
                break;
            case 3:
                double limit;
                cout << "Введіть денний ліміт (0 — стандартний, 1000 грн): ";
                while (!(cin >> limit) || limit < 0) 
                {
                    cout << "Помилка! Введіть невід'ємне число: ";
                    cin.clear();
                    cin.ignore(12345, '\n');
                }
                if (limit == 0) 
                {
                    daysLimit(spending, N); 
                } 
                else 
                {
                    daysLimit(spending, N, limit);
                }
                break;
            case 4:
                max3(spending , N);
                break;
            case 0:
                cout << "До побачення! " << endl << endl;
                break;
            default:
                cout << "Такого пункту немає. Спробуйте ще раз." << endl;
                goto menu;
            }
        } while (choice != 0);
    
    return 0;
}