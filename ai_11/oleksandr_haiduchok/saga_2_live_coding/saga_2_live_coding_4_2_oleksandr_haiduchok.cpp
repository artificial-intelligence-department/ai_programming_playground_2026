#include <iostream>
using namespace std;
int main(){
    const long long P = 1000005;
    long long n = 0;
    long long p = 0;
    if(!(cin >> n) || n < 0 || n > 1000000){
        return 0;
    }
    if(!(cin >> p) || p < 0 || p > 1000000){
        return 0;
    }
    cin >> n >> p;
    long long koord[P];
    int visited[P] = {0};
    for(int i = 0; i < n; i++){
        if(!(cin >> koord[i]) || koord[i] < 0 || koord[i] > 1000000){
        return 0;
    }
}
    long long sum = 0;
    for(int i = 0; i < n; i++){
        int minmin = 0;
        int indx = -1;
        for(int j = 0; j < n; j++){
            if(visited[j] == 0){
            int riz = koord[j] - p;
            if(riz < 0){
                riz = -riz;
            }
            if(indx == -1 || riz < minmin){
                minmin = riz;
                indx = j;
            }
        }
        }
        visited[indx] = 1;
        sum += minmin;
        p = koord[indx];
        cout << indx + 1 << " ";
    }
    cout << "\n";
    cout << sum << "\n";
    return 0;
    }

