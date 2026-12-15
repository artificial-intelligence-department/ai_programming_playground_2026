#include <iostream>
using namespace std;
int main()
{
    //Мені здається в третьомі і четвертому тест кейсі помилки
    int sum, age, card, day;
    if(!(cin >>sum))
    {
        cout <<"Не правильний ввід";
        return 0;
    }
    if(!(cin >>age))
    {
        cout <<"Не правильний ввід";
        return 0;
    }
    if(!(cin >>card))
    {
        cout <<"Не правильний ввід";
        return 0;
    }
    if(!(cin >>day))
    {
        cout <<"Не правильний ввід";
        return 0;
    }
    if(sum<0 || sum>1000000 || age<0 || age>120 || day<1 || day>7)
    {
        cout <<"Введенні дані не правильні";
        return 0;
    }
    int ans=0;
    if(age<=12 || age>=60)
    {
        ans+=10;
    }
    switch(day)
    {
        case 6:
        {
            ans+=5;
            break;
        }
        case 7:
        {
            ans+=5;
            break;
        }
        default:
        {
            break;
        }
    }
    if(card==1)
    {
        ans+=3;
    }
    if(sum>=1000)
    {
        ans+=2;
    }
    if(ans>15)
    {
        ans=15;
    }
    int sum_ans=sum*ans/100;
    cout <<ans <<endl;
    cout <<sum_ans <<endl;
    cout <<sum-sum_ans <<endl;
}