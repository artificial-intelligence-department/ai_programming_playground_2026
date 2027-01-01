#include <iostream>
#include <cstring>
using namespace std;

bool toDec(const char s[], long long& out1, long long& out2, long long& out3)
{
    int base = 16;
    int len = strlen(s);

    if(len == 0) 
    {
        cout << "масив пустий";
        return 0;
    }

    long long res = 0;
    for (int i = 0; i < len; i++)
    {
        char c = s[i];
        int d = -1;
        if(c >= '0' && c <= '9')
        {
            d = c - '0';
        }
        else if(c >= 'A' && c <= 'F')
        {
            d = 10 + (c - 'A');
        }
        if(d < 0) 
        {
            cout << "відємне число";
            return 0;
        }

        res = res * base + d;

        if(i == 1)
        {
            out1 = res;
            res = 0;
        }
        if(i == 3)
        {
            out2 = res;
            res = 0;
        }


    }    

    out3 = res;
    return 1;


}

int main() {

    char s[255];
    long long out1 = 0;
    long long out2 = 0;
    long long out3 = 0;
    cin >> s;
    if (strlen(s) != 8)
    {
        cout << "помилка вводу, масив завеликий/замалий";
        return 1;
    }

    toDec(s, out1, out2, out3);

    cout << out1 << " " << out2 << "\n";
    cout << out3/100 << '.';
    if(out3%100 < 10)
    {
        cout << '0' << out3%100;
    }
    else
    {
        cout << out3%100;
    }
    long long out4 = out3*out2;
    cout <<'\n';

    cout << out4/100 << '.';
    if(out4%100 < 10)
    {
        cout << '0' << out4%100;
    }
    else
    {
        cout << out4%100;
    }
    cout << '\n';
    int ccase = 0;
    if (out3 < 10000) ccase = 1;
    else if (out3 < 30000) ccase = 2;
    else if( out3 < 600) ccase = 3;
    else ccase = 4;

    switch (ccase)
    {
    case 1:
        cout << "CHEAP";
        break;
    case 2:
        cout << "MEDIUM";
        break;
    case 3:
        cout << "PREMIUM";
        break;
    case 4:
        cout << "LUXURY";
        break;
    default:
        break;
    }



    return 0;
}