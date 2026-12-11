#include <iostream>
using namespace std;
long long factorial(int x)
{
    if(x<=0)
    {
        return 1;
    }
    else
    {
        return x*factorial(x-1);
    }
}
int main()
{
    int n;
    cout <<"Введіть, будь ласка, число: ";
    cin >>n;
    if(n>=0)
    {
        cout <<"Факторіал цього числа: " <<factorial(n);
    }
    else
    {
        cout <<"Будь ласка, введіть ціле число і мінімум 0";
    }
}