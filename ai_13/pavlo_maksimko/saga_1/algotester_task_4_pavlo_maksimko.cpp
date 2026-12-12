/*Задача 0531 - "Веселі каруселі"
Максімко Павло - СШІ-13*/

#include <iostream>

using namespace std;

const int N_MAX = 100;

void bubbleSort(int *prices, int n);

int main()
{
    int k, n;
    cin >> k >> n;
    int prices[N_MAX];
    for(int i = 0; i < n; i++)
    {
        cin >> prices[i];
    }

    bubbleSort(prices, n);

    int count = 0;
    for(int i = 0; i < n; i++)
    {
        if(prices[i] > k) break;
        k -= prices[i];
        count++;
    }

    cout << count << endl;
    return 0;
}

void bubbleSort(int *prices, int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(prices[j] > prices[j + 1])
            {
                int t = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = t;
            }
        }
    }
    return;
}
