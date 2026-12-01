/*
    Задача: Яблука
    Автор: Гайдук Маргарита
    Група: ШІ-12
*/
#include <iostream>
using namespace std;
struct Basket 
{
    long long apples;
    long long price;
    long long best;
};
int main() {
    int n;
    long long b;
    cin >> n;
    Basket s[2000];
    for (int i = 0; i < n; i++)
    {
        cin >> s[i].apples;
    }
    cin >> b;
    for (int i = 0; i < n; i++)
    {
        cin >> s[i].price;
        s[i].best = s[i].price;
    }
    long long answer = 0;
    for (int k = 0; k < n; k++)
    {
        long long sum = k*b;
        for (int i = 0; i < n; i++)
        {
            int pos = (i + k) % n;
            if (s[pos].price < s[i].best)
            {
                s[i].best = s[pos].price;
            }
            sum += s[i].apples * s[i].best;
        }
        if ( k == 0 || sum < answer)
        {
            answer = sum;
        }
    }
    cout << answer << endl;
    return 0;
}