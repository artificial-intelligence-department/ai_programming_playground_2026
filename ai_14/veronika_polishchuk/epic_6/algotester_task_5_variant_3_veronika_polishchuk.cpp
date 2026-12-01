// Алготестер 5 лабораторна
// Поліщук Вероніка

#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    int N, M, x, y;

    cin >> N >> M;
    cin >> x >> y;

    int max_distance = -1;
    for (int i=0; i<N; i++){
        for (int j =0; j <M; j++){
            int distance = abs(x - (i+1)) + abs(y - (j+1));
           if (distance > max_distance) max_distance = distance; 
        }
    }

    int** arr = new int*[N];
    for (int i = 0; i < N; i++){
        arr[i] = new int[M]{};
    }


    for (int i=0; i<N; i++){
        for (int j =0; j <M; j++){
            int d = abs(x - (i + 1)) + abs(y - (j + 1));
            arr[i][j]=max_distance - d;
            cout<<arr[i][j] <<" ";
        }
        cout<<endl;
    }


    for (int i = 0; i < N; i++){
        delete[] arr[i];
    }
    delete[] arr;

    return 0;
}