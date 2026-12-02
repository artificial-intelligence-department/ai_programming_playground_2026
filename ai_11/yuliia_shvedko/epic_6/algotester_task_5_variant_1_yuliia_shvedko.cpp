#include <iostream>
using namespace std;

struct Ball{
    int n;
    int bit;
};

int main()
{
    Ball balls[8][8];
    int l = 0;
    unsigned long long a;
    cin >> a;
    int q[64];
    for(int i = 63; i >= 0; i--)
    {
        q[i] = (a >> i) & 1;
    }
    for(int i = 0; i < 8; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            balls[i][j].n = l;
            balls[i][j].bit = q[l];
            l++;
        }
    }
    int n;
    cin >> n;
    for(int k = 0; k < n; k++)
    {
        int r, c;
        cin >> r >> c;
        for(int i = 0; i < 8; i++)
        {
            for(int j = 0; j < 8; j++)
            {
                if(i == r - 1 || j == c - 1)
                {
                    if(balls[i][j].bit == 0)
                    balls[i][j].bit = 1;
                    else
                    balls[i][j].bit = 0;
                }
            }
        }
    }
    unsigned long long b = 0;
    for(int i = 0; i < 8; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            if(balls[i][j].bit == 1)
            b += (1ULL << balls[i][j].n);
        }
    }
    cout << b << endl;
    return 0;
}