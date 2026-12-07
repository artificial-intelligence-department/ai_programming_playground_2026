#include <iostream>

using namespace std;

int main(){
    int amount;
    cout<<"Введіть кількість членів ряду: ";
     if(!(cin>>amount) || amount < 0){
        cout<<"Помилка вводу"<<endl;
        return 1;
    }
    int count=0;
    int sum=0;
    int a=1;
    // Критерій 9 - використання циклу while для обчислення суми
    while(count++ < amount){
        sum+=a;
        a+=2;
    }
    cout<<"Сума="<<sum<<endl;
}