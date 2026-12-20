/*
Algotester task 5
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <cstdio>
#include <cmath>

using namespace std;

int main(){
    int n, m, x, y;
    cin>>n>>m;
    cin>>x>>y;
    int row = x - 1;
    if(n - x > row) row = n - x;
    int col = y - 1;
    if(m - y > col) col = m - y;
    int p = row + col;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= m; j++){
            int h = p - abs(i - x) - abs(j - y);
            if(j > 1) cout<<" ";
            cout<<h;
        }
        cout<<endl;
    }
}