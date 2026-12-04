/*
Задача: Лабораторна робота Algotester №5 
Автор: Вероніка Третяк
Варіант: №3
*/
#include <iostream>

using namespace std;

int main(){
int n, m, x, y;
cin >> n >> m;
cin >> x >> y;
int maxDist = 0;
for(int i = 1; i <= n; i++){
    for(int j = 1; j <= m; j++){
        int dist = abs(i - x) + abs(j - y);
        if(dist > maxDist){
            maxDist = dist;
        }
    }
}
for(int i = 1; i <= n; i++){
    for(int j = 1; j <= m; j++){
    int dist = abs(i - x) + abs(j - y);
    int h = maxDist - dist;
    cout << h << " ";
    }
    cout << endl;
}
return 0;

}