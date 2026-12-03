/*Задача 2447 - "Дужкова інверсія"
Максімко Павло - СШІ-13*/

#include <iostream>
#include <cstring>

using namespace std;

const int MAX = 5005;
const int INF = 1000000;

char s[MAX];

struct Balance
{
    int n;
    int *p;          
    bool *prefixOk; 
    int *suffixMin; 
};

Balance *createBalance(char *s, int n);
int myMax(int a, int b);
int myMin(int a, int b);
bool canFix(Balance *b);
void deleteBalance(Balance *&b);

int main()
{
    cin >> s;
    int n = strlen(s);

    if(n % 2 == 1)
    {
        cout << "impossible" << endl;
        return 0;
    }

    Balance *b = createBalance(s, n);
    if(canFix(b)) cout << "possible" << endl;
    else cout << "impossible" << endl;

    deleteBalance(b);
    return 0;
}

Balance *createBalance(char *s, int n)
{
    Balance *b = new Balance;
    b->n = n;
    b->p = new int[n + 1];
    b->prefixOk = new bool[n + 1];
    b->suffixMin = new int[n + 2];

    //'(' кладе дужку в стек (+1), ')' знімає її (-1)
    b->p[0] = 0;
    for(int i = 1; i <= n; i++)
    {
        if(s[i - 1] == '(') b->p[i] = b->p[i - 1] + 1;
        else b->p[i] = b->p[i - 1] - 1;
    }

    b->prefixOk[0] = true;
    for(int i = 1; i <= n; i++)
    {
        b->prefixOk[i] = b->prefixOk[i - 1] && b->p[i] >= 0;
    }

    b->suffixMin[n + 1] = INF;
    for(int i = n; i >= 0; i--)
    {
        b->suffixMin[i] = myMin(b->p[i], b->suffixMin[i + 1]);
    }
    return b;
}

int myMax(int a, int b)
{
    if(a > b) return a;
    return b;
}

int myMin(int a, int b)
{
    if(a < b) return a;
    return b;
}

bool canFix(Balance *b)
{
    int n = b->n;

    //Послідовність уже коректна - виправляти нічого не треба
    if(b->prefixOk[n] && b->p[n] == 0) return true;

    for(int l = 1; l <= n; l++)
    {
        if(!b->prefixOk[l - 1]) break;

        int base = b->p[l - 1];
        int maxInside = -INF;
        for(int r = l; r <= n; r++)
        {
            maxInside = myMax(maxInside, b->p[r]);
            if(maxInside > 2 * base) break; 

            int d = b->p[r] - base;
            if(b->p[n] - 2 * d == 0 && b->suffixMin[r + 1] - 2 * d >= 0) return true;
        }
    }
    return false;
}

void deleteBalance(Balance *&b)
{
    if(b == nullptr) return;
    delete[] b->p;
    delete[] b->prefixOk;
    delete[] b->suffixMin;
    delete b;
    b = nullptr;
}
