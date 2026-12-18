/*
   Автономність портативної зарядної станції
   Соколовський Дмитро
   ШІ-12
*/
#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
using namespace std;
int main()
{
    string model;
    double C,eff,P;
    int years,charge;

    //  Введення даних

    cout<<"Модель станції: ";
    cin>>model;
    cout<<"Паспортна ємність (Вт*год): ";
    cin>>C;
    cout<<"Вік станції (років): ";
    cin>>years;
    cout<<"Рівень заряду (%): ";
    cin>>charge;
    cout<<"ККД інвертора (%): ";
    cin>>eff;
    cout<<"Потужність приладу (Вт): ";
    cin>>P;
    if (model.length() > 31)
    {
        cout<<"Помилка: Модель станції не повинна перевищувати 31 символ!"<<endl;
        return 1;
    }
    if (C <= 0)
    {
        cout<<"Помилка: Паспортна ємність повинна бути додатнім числом!"<<endl;
        return 1;
    }
    if (years < 0 or years > 20)
    {
        cout<<"Помилка: Вік станції не може бути від'ємним числом!"<<endl;
        return 1;
    }
    if (charge < 0 or charge > 100)
    {
        cout<<"Помилка: Рівень заряду повинен бути в межах від 0 до 100!"<<endl;
        return 1;
    }
    if (eff <= 0 or eff >= 100)
    {
        cout<<"Помилка: ККД інвертора повинен бути в межах від 0 до 100!"<<endl;
        return 1;
    }
    if (P <= 0)
    {
        cout<<"Помилка: Потужність приладу повинна бути додатнім числом!"<<endl;
        return 1;
    }

    // Обчислення даних

    double C_eff = C * pow((1.0 - 0.02), years);
    double E_stored = C_eff * (charge / 100.0);
    double E_useful = E_stored * (eff / 100.0);
    double E_loss = E_stored - E_useful;
    double T = E_useful / P;
    int h = (int)T;
    int m = (int)((T - h) * 60.0);

    // Вивід даних

    cout<<endl;
    cout<<fixed;

    cout<<"Модель станції:  "<<model<<endl;
    cout<<"Паспортна ємність: "<<fixed<<setprecision(1)<<C<<" Вт·год"<<endl;
    cout<<"Вік станції: "<<years<<" років"<<endl;
    cout<<"Фактична ємність: "<<fixed<<setprecision(1)<<C_eff<<" Вт·год"<<endl;
    cout<<"Рівень заряду: "<<charge<<"%"<<endl;
    cout<<"ККД інвертора: "<<fixed<<setprecision(2)<<eff<<"%"<<endl;   
    cout<<"Запас енергії:"<<fixed<<setprecision(1)<<E_stored<<" Вт·год"<<endl;
    cout<<"Корисна енергія: "<<E_useful<<" Вт·год"<<endl;
    cout<<"Втрати енергії: "<<E_loss<<" Вт·год"<<endl;
    cout<<"Час роботи приладу: "<<setprecision(2)<<T<< " год = "<<h<<" год "<<setfill('0')<<setw(2)<<m<<" хв "<<endl;
    return 0;
}