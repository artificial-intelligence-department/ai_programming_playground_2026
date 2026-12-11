// Дракон і кросворд

#include <iostream>

int main()
{
    int n, m;
    std::cin >> n >> m;

    char **matrix = new char *[n];
    for (int i = 0; i < n; i++)
        matrix[i] = new char[m];

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            std::cin >> matrix[i][j];
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            bool is_repeated = false;

            for (int col = 0; col < m; col++)  // Вимога 11: Використання операторів break і continue (Достроково виходимо, бо повтор вже знайдено. Пропускаємо саму поточну клітинку)
            {
                if (col == j)
                    continue;

                if (matrix[i][col] == matrix[i][j])
                {
                    is_repeated = true;
                    break;
                }
            }

            if (!is_repeated)
            {
                for (int row = 0; row < n; row++)
                {
                    if (row == i)
                        continue;

                    if (matrix[row][j] == matrix[i][j])
                    {
                        is_repeated = true;
                        break;
                    }
                }
            }

            if (!is_repeated)
                std::cout << matrix[i][j];
        }
    }

    std::cout << "\n";


    for (int i = 0; i < n; i++)
        delete[] matrix[i];
    delete[] matrix;

    return 0;
}