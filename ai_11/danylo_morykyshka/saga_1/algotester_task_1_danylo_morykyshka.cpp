#include <iostream>
using namespace std;
int main()
{
    // Оголошую цілочисельні змінні для встановлення розмірів двовимірного масиву:
    int n;
    int m;
    cin >> n >> m;
    // Оголошую двовимірний масив для його подальшої обробки(пошуку максимуму та мінімуму):
    int ticket[n][m];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> ticket[i][j];
        }
    }
    int maxInRow[m] = {0};
    for (int j = 0; j < m; j++)
    {
        int max = ticket[0][j];
        for (int i = 0; i < n; i++)
        {
            if(ticket[i][j] > max){
                max = ticket[i][j];
            }
        }
        maxInRow[j] = max;
    }
    int min = maxInRow[0];
    for (int i = 0; i < m; i++)
    {
        if(maxInRow[i] < min){
            min = maxInRow[i];
        }
    }
    cout << min;
}