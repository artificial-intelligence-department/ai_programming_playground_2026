//Упорядкуй коней
#include <iostream>
using namespace std;
int main()
{
    int n, m;
    cin >>n >>m;
    int* x = new int[n];
    for(int i=0; i<n; i++)
    {
        cin >>x[i];
    }
    int num=1;
    for(int i=0; i<n-1; i++)
    {
        if(x[i+1]!=x[i]+1){num++;}
    }
    if(m>=num)
    {
        cout <<"Yes";
    }
    else
    {
        cout <<"No";
    }
    delete[] x;
}