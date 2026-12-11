#include <iostream>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    int a[1000][1000]; // 7. в коді використаний двовимірний масив: зберігає таблицю лотереї, де i це рядок, а j стовпець
    for (int i = 0; i < n; i++)
    {
        for (int j= 0; j < m; j++)
        {
            cin >> a[i][j];
        }
    }
    int answer;
    for (int j = 0; j < m; j++)
    {
        int *p = &a[0][j]; //17. в коді використано вказівники: p вказує на клітинку стовпця, а *p дає число з неї
        int max = *p;
        for (int i = 1; i < n; i++)
        {
            p = &a[i][j];
            if (*p > max) //5. в коді використані умовні оператори та розгалуження: перевіряє, чи число в клітинці більше за поточний максимум стовпця
            {
                max = *p; 
            }
        }
        if (j == 0 || max < answer)
        {
            answer = max;
        }
    }
    cout << answer;
    return 0;
}