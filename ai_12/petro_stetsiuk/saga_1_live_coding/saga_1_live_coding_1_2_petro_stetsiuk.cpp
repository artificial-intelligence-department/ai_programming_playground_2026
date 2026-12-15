#include <iostream>
int rec(int a[],int n,int i,int s,int &qunt,int &mins)
{
    if(s-a[i]==0){qunt++;mins++;return 0;}

    /* Потрібно доробити рекурсію яка б дивилась чи ціна підходить, і робити розгалуження типу або взяти предмет та
    зменшити бюджет або ні, якщо на певному кроці можливо що s=0 це кінець і треба вертатись і передати найменшу кількість 
    речей в кошику ну і по ходу додавати кожен раз як знайшли інший варіант кошику в змінну qunt
    :)
    */
}
using namespace std;
int main()
{
    int n,s,qunt=0,mins=0,a[21];
    cin>>n;
    if(cin.fail()||n<1||n>20){cout<<"Wrong input"<<endl;return 0;}
    cin>>s;
    if(cin.fail()||s<0||s>2000){cout<<"Wrong input"<<endl;return 0;}
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
        if(cin.fail()||a[i]<1||a[i]>500){cout<<"Wrong input"<<endl;return 0;}
    }

}