#include <iostream>

using namespace std;

int main(){
    int N, M;
    cin >> N >> M;
    int x, y;
    cin >> x >> y;
    x = x - 1; y = y - 1;
    int **a = new int*[N];
    for(int i=0;i<N;i++){
        a[i] = new int[M];
    }
    int x_min = 0, y_min = 0, t_1 = 0, t_2 = 0;
    for(int i=0;i<N;i++){
        int tmp = x - i;
        tmp = (tmp < 0) ? -tmp : tmp;
        if(tmp > t_1){
            t_1 = tmp;
            x_min = i;
        }
    }
    for(int i=0;i<M;i++){
        int tmp = y - i;
        tmp = (tmp < 0) ? -tmp : tmp;
        if(tmp > t_2){
            t_2 = tmp;
            y_min = i;
        }
    }
    a[x][y] = t_1 + t_2;
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            t_1 = x - i;
            t_1 = (t_1 < 0) ? -t_1 : t_1;
            t_2 = y - j;
            t_2 = (t_2 < 0) ? -t_2 : t_2;
            a[i][j] = a[x][y] - (t_1 + t_2);
        }
    }
    for(int i=0;i<N;i++){
        for(int j=0;j<M;j++){
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }

    for(int i=0;i<N;i++){
        delete[] a[i];
    }
    delete[] a;
}