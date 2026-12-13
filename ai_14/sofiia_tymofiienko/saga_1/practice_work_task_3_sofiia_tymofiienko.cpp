#include <iostream>
#include <cmath>
using namespace std;
void validation( double &x){
   while (cin.fail() || x <=0){
    if(cin.fail()){
        cin.clear();
        cin.ignore(1000, '\n');
    cout<<"Введіть числове значення!"<<endl;
   }else{
        cout<<"Введіть числове значення більше за 0! Спробуйте ще раз: "<<endl;
   }
 cin>>x;
}
}
int main(){
//Задача про вартість покупки
double note;
cout<<"Ціна зошита (грн.): ";
cin>>note;
validation(note);
double cover;
cout<<"Ціна обкладинок (грн.): ";
cin>>cover;
validation(cover);
double val;
cout<<"Кількість комплектів (грн.): ";
cin>>val;
validation(val);
double sale;
    sale=(note+cover)*val;
    cout<<"Вартість покупки: "<<sale<<" (грн.)"<<endl;
//Задача про верстат
double KOL;
cout<<"Введіть потужність верстату (кількість виготовлених шайб за годину): ";
cin>>KOL;
validation(KOL);
double num8=7*KOL;
cout<<"Виготовлено за 8 годин (1 година на профілактиці): "<<num8<<endl;
double workday2=14*KOL;
cout<<"Виготовлено за робочий день при двозмінній роботі (2 години на профілактиці): "<<workday2<<endl;
double month=26*num8;
cout<<"Виготовлено за місяць (4 вихідних дні, щозміни 1 година на профілактиці): "<<month<<endl;

    return 0;
}
