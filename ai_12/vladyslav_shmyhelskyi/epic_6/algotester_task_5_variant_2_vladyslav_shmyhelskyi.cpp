
#include <iostream>
using namespace std;

int main()
{
    int N, M;
    cin >> N >> M;

    char **arr = new char *[N];

    for (int i = 0; i < N; i++)
        arr[i] = new char[M];


    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
            cin >> arr[i][j];
    }

    
    for (int j = 0; j < M; j++)
    {
        int pos = N - 1; // дивимось  від низу 

        for (int i = N - 1; i >= 0; i--)
        {
            if (arr[i][j] == 'X')
            {
                pos = i - 1; // нижче каменя нічого не може пройти, тому новий низ для стовпця
            }
            else if (arr[i][j] == 'S')
            {
                arr[i][j] = 'O';
                arr[pos][j] = 'S';
                pos--;
            }
        }
    }


    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
            cout << arr[i][j];

        cout << endl;
    }


    for (int i = 0; i < N; i++)
        delete[] arr[i];

    delete[] arr;

    return 0;
}
