#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

void fromDec(int n, int base, char r[])
{
    int d = 0;
    int i = 0;
    int nn = n;
    int bbase = base;
    while(nn > 0)
    {
        
        d = nn % base;
        cout << d;
        if(d >= 0 || d <= 9)
        {
            r[i] = '0' + d;
        }
        else if(d>= 10 || d <= 15)
        {
            r[i] = 'A' + (d-10);
        }

        nn = nn/bbase;
        i++;
  
        cout << r[i];

    }
    char temp;
    int lenr = strlen(r);
    for (int i = 0; i < lenr; i++)
    {
        temp = r[i];
        r[i] = r[lenr-i];
        r[lenr-i]=temp;
    }
    for(int i = 0; i < lenr; i++)
    {
        cout << r[i];
    }

}

int main(){
    int n = 0;
    int b = 0;
    char res[255];

    cin >> n >> b;
    fromDec(n,b,res);

}