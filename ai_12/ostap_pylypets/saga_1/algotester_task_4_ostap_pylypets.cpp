//сузір'я
#include <iostream>
#include <algorithm>
using namespace std;

int parent[10005];
int edgesCount[10005];
int constellations[10005];

int findSet(int v){
    if (parent[v] == v){
        return v;
    }
    return parent[v] = findSet(parent[v]);
}

int main(){
    int n = 0, m = 0;
    if (!(cin >> n >> m)){
        return 0;
    }

    for (int i = 1; i <= n; i++){
        parent[i] = i;
        edgesCount[i] = 0;
    }

    for (int i = 0; i < m; i++){
        int a = 0, b = 0;
        cin >> a >> b;

        int rootA = findSet(a);
        int rootB = findSet(b);

        if (rootA != rootB){
            parent[rootB] = rootA;
            edgesCount[rootA] += edgesCount[rootB] + 1;
        } else {
            edgesCount[rootA]++;
        }
    }

    int k = 0;
    for (int i = 1; i <= n; i++){
        if (parent[i] == i){
            constellations[k] = edgesCount[i];
            k++;
        }
    }

    sort(constellations, constellations + k);

    cout << k << "\n";
    for (int i = 0; i < k; i++){
        cout << constellations[i] << "\n";
    }

    return 0;
}