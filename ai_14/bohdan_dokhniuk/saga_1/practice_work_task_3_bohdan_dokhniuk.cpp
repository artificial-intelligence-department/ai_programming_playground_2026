
#include <iostream>
#include <cmath>
using namespace std;
int main () {
    //використано дійсні змінні 
    double cina_zoshita;
    double cina_obkladinok;
    int kilkist_kompl;
    double vartist=0;
    cout<<"Ціна зошита (грн.): "<<endl;
    cin>>cina_zoshita;
    cout<<"Ціна обкладинок (грн.): "<<endl;
    cin>>cina_obkladinok;
    cout<<"Кількість комплектів (грн.): "<<endl;
    cin>>kilkist_kompl;
    //використано цикл while
    while(kilkist_kompl>0){
    vartist+=(cina_zoshita+cina_obkladinok);
    kilkist_kompl--;
    }
    cout<<"Вартість покупки:"<<vartist<<endl;

    //Виконання 2 пункту завдання номер 3

    //використано оператори виведення та введення даних 
    double r;
    const double p=3.1415;
    cout<<"Введіть радіус: "<<endl;
    cin>>r;
    double V,S;
    V = (3.0/4.0) * p * pow(r, 3);
    S=4*p*pow(r,2);
    cout<<"V: "<<V<<endl;
    cout<<"S: "<<S;
    
return 0;
}

    