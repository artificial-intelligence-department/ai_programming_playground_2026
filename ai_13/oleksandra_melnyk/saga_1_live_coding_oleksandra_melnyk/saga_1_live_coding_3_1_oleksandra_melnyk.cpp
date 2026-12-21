#include <iostream>
using namespace std;
int main()
{
    int sum;
    int age;
    int day;
    int card;
    int discont=0;
    cin>>sum;
    if (sum<0 || sum>1000000){
        cout<<"Помилка! Сума покупки має бути в межах 0-1000000"<<endl;
        return 0;
    }
    cin>>age;
    if (age<0 || age>120){
        cout<<"Помилка. Вік має бути в межах 0-120"<<endl;
        return 0;
    }
    cin>>card;
    if (card!=0 && card!=1){
        cout<<"Помилка.Введіть коректнезначення карти. 1-є. 0-немає."<<endl;
        return 0;
    }
    cin>>day;
    if (day<1 || day>7){
        cout<<"Помилка. День має бути в межах 1-7"<<endl;
        return 0;
    }
    if (age<12 || age>60){
        discont+=10;
    }
    if (card==1){
        discont+=3;
    }
    if (sum>=100000){
        discont+=2;
    }
    switch(day){
        case 1:
        {
            discont+=0;
            break;
        }
        case 2:
        {
            discont+=0;
            break;
        }
        case 3:
        {
            discont+=0;
            break;
        }
        case 4:
        {
            discont+=0;
            break;
        }
        case 5:
        {
            discont+=0;
            break;
        }
        case 6:
        {
            discont+=5;
            break;
        }
        case 7:
        {
            discont+=5;
            break;
        }
        default:
        cout<<"Помилка! Немає такого дня"<<endl;
        break;
    }
    if (discont>15){
        discont=15;
    }
    long sum1=(sum*discont)/100.0;
    cout<<discont<<endl<<sum1<<endl<<sum-sum1<<endl;
    return 0;
}