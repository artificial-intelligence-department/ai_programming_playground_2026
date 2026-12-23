#include <iostream>
using namespace std;
int value(int a, int b, int M, int day)
{
    if(day==1)
    {
        return a;
    }
    if(day==2)
    {
        return b;
    }
    if(value(a, b, M, day-1)+value(a, b, M, day-2)<M)
    {
        return value(a, b, M, day-1)+value(a, b, M, day-2);
    }
    else
    {
        return M;
    }
}
int main()
{
    int a, b, M, n;
    if(!(cin >>a))
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    if(!(cin >>b))
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    if(!(cin >>M))
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    if(!(cin >>n))
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    if(a<1 || b<1 || a>M || b>M || M>1000 || n<1 || n>30)
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    int ans1=value(a, b, M, n);
    int ans2=0;
    int ans3=0;
    for(int i=1; i<=n; i++)
    {
        ans2+=value(a, b, M, i);
    }
    for(int i=1; i<=n; i++)
    {
        if(value(a, b, M, i)==M)
        {
            ans3=i;
            break;
        }
    }
    cout <<ans1 <<endl;
    cout <<ans2 <<endl;
    cout <<ans3 <<endl;
}