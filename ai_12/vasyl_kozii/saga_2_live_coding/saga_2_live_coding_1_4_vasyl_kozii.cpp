#include <iostream>
#include <cstdio>
#include <cmath>
using namespace std;
int main()
{
    int h;
    scanf("%x", &h);
    cout <<h <<endl;
    cout <<h%16 <<endl;
    h=h/16;
    cout <<h%16 <<endl;
    h=h/16;
    cout <<h <<endl;
}