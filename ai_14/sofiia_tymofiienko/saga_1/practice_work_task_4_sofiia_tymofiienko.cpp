#include <iostream>
using namespace std;
int main(){
double a;
cout<<"Введіть нижню межу: ";
cin>>a;
while (cin.fail()){
if (cin.fail()){
    cin.clear();
    cin.ignore(1000, '\n');
    cout<<"Введіть цифрове значення, спробуйте ще раз: ";
    cin>>a;
}
}
double b;
cout<<"Введіть верхню межу (повинна бути більшою за нижню! ): ";
cin>>b;
while (cin.fail()||b<a){
if (cin.fail()){
    cin.clear();
    cin.ignore(1000, '\n');
    cout<<"Введіть цифрове значення, спробуйте ще раз: ";
}else{
    cout<<"Значення верхньої межі повинно бути  більшим за значення нижньої межі, спробуйте ще раз: ";
}
    cin>>b;
}
int n;
cout<<"Введіть кількість прямокутників: ";
cin>>n;
while (cin.fail()|| n<=0){
    if (cin.fail()){
    cin.clear();
    cin.ignore(1000, '\n');
    cout<<"Введіть цифрове значення, спробуйте ще раз: ";
}else{
    cout<<"Кількість прямокутників повинна бути більшою за нуль! Спробуйте ще раз: ";
}
    cin>>n;
}
    double h=(b-a)/n;
    double sum=0;
    for (double x=a; x<b; x+=h){
        sum+=5*x*x-x+2;
    }
    sum=sum*h;
    cout<<"Інтеграл дорівнює: "<<sum<<endl;
    return 0;
}
