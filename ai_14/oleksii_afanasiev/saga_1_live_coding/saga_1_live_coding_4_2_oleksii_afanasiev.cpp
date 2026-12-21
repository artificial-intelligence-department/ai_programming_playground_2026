#include <iostream>
using namespace std;

int main()
{
    int n, B;
    cin >> n >> B;

    int prices[2000];
    int pairs[4000000];

    for(int i = 0; i < n; i++)
    {
        cin >> prices[i];
    }

    for(int i = 0; i < n; i++)
    {
        for(int j = i * n + 1; j < i * n + n; j++)
        {
            pairs[j] = prices[i] + prices[];
        }
    }

    for(int i = 0; i < n; i++)
    {
        cout << pairs[i] << " ";
    }


}