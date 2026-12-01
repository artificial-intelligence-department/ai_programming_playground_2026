// Self Practice «Лотерея»
// Онишко Даніель, ШІ-14


#include <iostream>

using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;

    // матриця n x m у динамічній памʼяті
    int **table = new int*[n];
    for (int r = 0; r < n; r++)
        table[r] = new int[m];

    for (int r = 0; r < n; r++)
        for (int c = 0; c < m; c++)
            cin >> table[r][c];

    int answer = 0;
    for (int c = 0; c < m; c++)
    {
        // максимум стовпця c обхід зі зміною
        int columnMax = table[0][c];
        for (int r = 1; r < n; r++)
            if (table[r][c] > columnMax)
                columnMax = table[r][c];

        if (c == 0 || columnMax < answer)
            answer = columnMax;
    }

    cout << answer << endl;

    for (int r = 0; r < n; r++)
        delete[] table[r];
    delete[] table;
    table = nullptr;

    return 0;
}