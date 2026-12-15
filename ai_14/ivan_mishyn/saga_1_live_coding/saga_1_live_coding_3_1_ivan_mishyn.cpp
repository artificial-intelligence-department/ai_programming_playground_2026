#include <iostream>
using namespace std;

int main(){
    int sum,age,day,card;
    while(!(cin>>sum) || sum<0 || sum>1000000){
        cin.clear();
        cin.ignore(10000, '\n');
        cout<<"Некоректний ввід\n";
    }

    while(!(cin>>age) || age<0 || age>120){
        cin.clear();
        cin.ignore(10000, '\n');
        cout<<"Некоректний ввід\n";
    }

    while(!(cin>>card) || card<0 || card>1){
        cin.clear();
        cin.ignore(10000, '\n');
        cout<<"Некоректний ввід\n";
    }

    while(!(cin>>day) || day<1 || day>7){
        cin.clear();
        cin.ignore(10000, '\n');
        cout<<"Некоректний ввід\n";
    }
    cout<<"\nawd";
    int vd=0;
    if(age>=60 || age<=12){
        vd+=10;
    }
    switch (day)
    {
        case 6:
        vd+=5;
        break;
        case 7:
        vd+=5;
        break;
        default:
        break;
    }
    if(card==1){
        vd+=3;
    }
    if(!(sum < 100000) ){
        vd+=2;
    }
    if(vd>15){
        vd=15;
    }
    cout<<"\n"<<vd;
    cout<<"\n"<<(sum*vd)/100;
    cout<<"\n"<<sum-((sum*vd)/100);

    return 0;
}