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
int main()
{
    int x, y;
    cin>>x >>y;
    cout <<NSD(x, y);
}