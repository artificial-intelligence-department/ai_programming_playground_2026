#include <iostream>
using namespace std;
int NSD(int x, int y)
{
    if(y==0)
    {
        return x;
    }
    else
    {
        return NSD(y, x%y);
    }
}
int SuperNSD(int* x, int n)
{
    int ans=x[0];
    for(int i=1; i<n; i++)
    {
        ans=NSD(ans, x[i]);
    }
    return ans;
}
int main()
{
    int n;
    cin >>n;
    if(n<1 || n>100)
    {
        cout <<"Введіть, будь ласка, n від 1 до 100";
        return 0;
    }
    int*x = new int[n];
    int number;
    for(int i=0; i<n; i++)
    {
        if(cin >>number)
        {
            x[i]=number;
        }
        else
        {
            cout <<"Не правильний ввід";
            return 0;
        }
    }
    int ans=SuperNSD(x, n);
    int sum=0;
    cout <<ans <<endl;
    for(int i=0; i<n; i++)
    {
        cout <<x[i]/ans <<" ";
        sum+=x[i]/ans;
    }
    cout <<endl;
    cout <<sum;
    delete[] x;
}