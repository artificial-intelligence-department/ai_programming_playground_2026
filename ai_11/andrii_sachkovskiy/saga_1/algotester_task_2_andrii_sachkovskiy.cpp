// Andrii Sachkovskyi AI-11 Algotester 0101
#include <iostream>
using namespace std;
// параметри функції: таблиця, її розміри і координати клітинки, яку перевіряємо
bool check(const char a[100][100], int n, int m, int i, int j){
    for (int k = 0; k < m; k++){
        if (k == j) continue;
        if (a[i][k] == a[i][j]) return false;
    }
    for (int k = 0; k < n; k++){
        if (k == i) continue;
        if (a[k][j] == a[i][j]) return false;
    }
    return true;
}
int main(){
    // двовимірний масив: зберігає таблицю букв кросворду
    char a [100][100];
    int n , m ; 
    cin>>n;
    cin>>m;
    for (int i = 0 ; i < n ; i++){
        for(int j = 0 ;j < m ; j ++ ){
            cin>>a[i][j];
        }
    }
for (int i = 0 ; i < n ; i ++){
    for (int  j = 0 ; j < m ; j ++){
if (check(a, n, m, i, j)){
    cout << a[i][j];
}}}
}