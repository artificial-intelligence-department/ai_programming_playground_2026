/*
    Задача: Алготестер. Лабораторна робота №5. Варіант №3
    Автор: Гайдук Маргарита
    Група: ШІ-12
*/
#include <iostream>
using namespace std;
int main() {
    int N, M;
    int x, y;
    cin >> N >> M;
    cin >> x >> y;
    x = x - 1;
    y = y - 1;
    int a[1000][1000];
    int maxV = 0;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            a[i][j] = abs(i - x) + abs(j - y);
            if (a[i][j] > maxV)
            {
                maxV = a[i][j];
            }
        }
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            a[i][j] = maxV - a[i][j];
        }
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            cout << a[i][j] << " ";
        }
        cout << "\n";
    }
    return 0;
}