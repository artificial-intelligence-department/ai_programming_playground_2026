/*
Задача: Self Practice Task 2 (Дороги та міста)
Виконав: Сукач Андрій (ШІ-14)
*/
#include <iostream>

using namespace std;

struct City {
    int parent, size;
};

City dsu[100005];

int find_boss(int v) {
    if (dsu[v].parent == v) return v;
    return dsu[v].parent = find_boss(dsu[v].parent);
}

int main(){
    int n,m;
    cin >> n >> m;

    int comp = n;
int a, b;

for (int i = 1; i < n; i++){
      dsu[i].parent = i;
        dsu[i].size = 1;
}

for (int i = 0; i < m; i++){
  
    cin >> a >> b;
    a = find_boss(a); //заміна на номери головних босів
    b = find_boss(b);
    if (a != b){
        if (dsu[a].size > dsu[b].size){
            dsu[b].parent = a;
            dsu[a].size += dsu[b].size; // перезапис з b в а
            comp--;
        } else {
            int temp = dsu[a].size;
            dsu[a].parent = b;
            dsu[b].size += temp;
            comp--;
        }
    }
    cout << comp << endl;
}

return 0;
}