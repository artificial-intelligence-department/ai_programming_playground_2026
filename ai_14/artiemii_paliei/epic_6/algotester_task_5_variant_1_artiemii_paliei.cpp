#include <iostream>

struct Ball
{
    int n;
    bool visited = false;
};

int main()
{
    Ball matrix[8][8] = {};
    unsigned long long a, n, b = 0;
    int baloon = 1, r, c;

    std::cin >> a;
    std::cin >> n;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            bool light = (a >> baloon-1) & 1;
            light ? matrix[i][j].n = baloon : matrix[i][j].n = -baloon;
            baloon++;
        }
    }

    for (int i = 0; i < n; i++)
    {
        std::cin >> r >> c;
        r--;
        c--;
        for (int j = 0; j < 8; j++)
        {
            if (!(matrix[r][j].visited))
            {
                matrix[r][j].n *= -1;
                matrix[r][j].visited = true;
            }
            if (!(matrix[j][c].visited))
            {
                matrix[j][c].n *= -1;
                matrix[j][c].visited = true;
            }
        }
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                matrix[i][j].visited = false;
            }
        }
    }

    for (int i = 7; i >= 0; i--)
    {
        for (int j = 7; j >= 0; j--)
        {
            if (matrix[i][j].n > 0)
            {
                b++;
            }
            if (i + j != 0)
                b = b << 1;
        }
    }

    std::cout << b << std::endl;

    return 0;
}