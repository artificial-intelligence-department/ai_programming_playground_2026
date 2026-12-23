#include <iostream>
using namespace std;

int main(){
    int n, p;
    cin >> n >> p;
    if(n < 1 || n > 1001 || p < -1 || p > 1000001){
        cout << "\nНекоректні значення\n";
        return 0;
    }
    long long x[1000];
    long long visited[1000];

    for(int i = 0; i < n; i++){
        cin >> x[i];
        if(x[i] < -1 || x[i] > 1000001){
            cout << "\nНекоректне значення\n";
            return 0;
        }
        visited[i] = 0;
    }

    long long order[1000];
    long long current = p;
    long long totalLen = 0;

    for(int i = 0; i < n; i++){
        int idx = -1;
        long long length = 0;
        for(int j = 0; j < n; j++){
            if(visited[j] == 0){
                long long len = current - x[j];
                if(len < 0){
                    len = -len;
                }
                if(idx == -1 || len < length){
                    idx = j;
                    length = len;
                }
            }
        }
        visited[idx] = 1;
        order[i] = idx + 1;
        totalLen += length;
        current = x[idx];
    }

    for(int i = 0; i < n; i++){
        cout << order[i] << " ";
    }
    cout << '\n';
    cout << totalLen << '\n';
    return 0;
}