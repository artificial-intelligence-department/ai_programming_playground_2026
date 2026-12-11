//Підкови
#include <iostream>
using namespace std;
int main()
{
    double n, k, c;
    cin >>n >>k >>c;
    double a=4*n/k;
    if(a==int(a)){cout <<a*c;}
    else{cout <<(int(a)+1)*c;}
}