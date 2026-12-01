#include <iostream>

using namespace std;
int matrix[8][8];

void check(int a, int b)
{
    for (int i = 0; i < 8; i++)
    {
        matrix[i][b] ^= 1ULL;
        matrix[a][i] ^= 1ULL;
    }
    matrix[a][b] ^= 1ULL;
}


int main()
{
    unsigned long long board;
    cin >> board;
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            int index = 8*i + j;
            matrix[i][j] = board >> index & 1ULL;
        }
    }
    int N;
    cin>> N;
    int x, y;
    for (int i = 0; i < N; ++i)
    {
    cin >> x >>y;
    check(x-1, y-1);
    }
unsigned long long result = 0;
for (int i = 7; i >= 0; --i) {
    for (int j = 7; j >= 0; --j) {
        result = (result << 1) | matrix[i][j];
    }
}

    cout << result;
}

