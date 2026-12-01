/*
Задача: Lab 5v2
Виконав: Афанасьєв Олексій (ШІ-14)
*/

#include <iostream>
#include <string>

using namespace std;

int main()
{
    string cave[1000];

    int N, M;
    cin >> N >> M;

    for(int i = 0; i < N; i++)
    {
        cin >> cave[i];
    }


    for(int j = 0; j < M; j++)
    {
        int k = N - 1;
        for(int i = N - 1; i >= 0; i--)
        {
            if(cave[i][j] == 'S')
            {   
                cave[i][j] = 'O';
                cave[k][j] = 'S';
                k--;
            }
            else if(cave[i][j] == 'X')
            {

                k = i - 1;
            }
        }
    }

    for(int i = 0; i < N; i++)
    {
        cout << cave[i] << endl;
    }

    return 0;
}
