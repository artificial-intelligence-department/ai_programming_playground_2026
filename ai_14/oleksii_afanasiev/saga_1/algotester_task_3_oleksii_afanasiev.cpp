#include <iostream>
using namespace std;

int main()
{
    const int N = 8; // 4. Цілочисельна константа для задання розмірності масиву

    char board[N][N]; // 7. Двовимірний масив для збереження клітинок дошки

    int white = 0;
    int mistakes = 0;

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            cin >> board[i][j];
        }
    }

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            if(board[i][j] == 'B') continue;
            white++;

            if((i + j) % 2 != 0) mistakes++;
        }
    }

    if(white != 32) cout << "NI" << endl;
    else
    {
        cout << "TAK" << endl;
        cout << mistakes << endl;
    }

    return 0;
}

