#include <iostream>
using namespace std;

//13. в коді використано параметри та аргументи функції, для можливості повторного використання за потреби
float totalCost(float notebook_cost, float case_cost, int N){
    return N*(notebook_cost+case_cost);
}
// 16. в коді використано власну структуру даних: параметри верстата
struct Verstat{
    int KOL;        
    int hours;     
    int shifts;     
    int prof_time;  
};
int main(){
    float notebook_cost = 0;
    float case_cost = 0;
    int N = 0;
    do{
        cout<<"Пункт 1.\nВведіть початкові дані:\nЦіна зошита(грн.) > ";
        cin>>notebook_cost;
    }while(notebook_cost<0); //8. в коді використаний do while цикл, щоб вивід мені відбувся хоча б один раз точно
    do{
        cout<<"Ціна обкладинок(грн.) > ";
        cin>>case_cost;
    }while(case_cost<0);
    while(true){
        cout<<"Кількість комплектів > ";
        cin>>N;
        if(N>=0) break; //11.1 в коді використано оператор break, для виходу з цикла
    }
    float total = totalCost(notebook_cost, case_cost, N); 
    cout<<"Вартість покупки: "<<total<<" грн.\n";

    cout<<"Пункт 2.\n";
    Verstat ver = {2,8,2,1};
    cout<<"Продуктивність: "<<ver.KOL<<" деталей/год.\n";
    int per_shift = ver.KOL*ver.hours;
    cout<<"Кількість шайб виготовленних за 8-ми годину зміну: "<<per_shift<<endl;
    int per_day = per_shift*ver.shifts;
    cout<<"Кількість шайб виготовленних за робочий день при двозмінній роботі: "<<per_day<<endl;
    const int days = 30; //4. в коді використана як мінімум одна цілочисельна константа, кількість днів місяця константа при виконанні
    int weekend_a_month = 4;
    int per_month=(days-weekend_a_month)*per_day-ver.prof_time*ver.shifts*(days-weekend_a_month)*ver.KOL;
    cout<<"Кількість шайб виготовленних за 30-ти денний місяць, з 4 вихідними та щозмінній 1 годині профілактики, при якій верстат не працює: "<<per_month<<endl;
    return 0;
}