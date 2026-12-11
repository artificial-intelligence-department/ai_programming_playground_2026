//Поділ пасовища
#include <iostream>
using namespace std;
int main()
{
    int n;
    cin >>n;
    int * x = new int[n];
    for(int i=0; i<n; i++)
    {
        cin >>x[i];
    }
    long long sum=0;
    long long max=x[0];
    for(int i=0; i<n-1; i++)
    {
        sum+=x[i];
        if(sum>max)
        {
            max=sum;
        }
    }
    sum+=x[n-1];
    cout <<(2*max-sum);
    delete[] x;
}