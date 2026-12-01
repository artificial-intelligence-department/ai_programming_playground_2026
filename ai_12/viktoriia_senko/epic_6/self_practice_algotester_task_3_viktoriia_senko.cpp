//Задача №0009 "Дороги та міста"
#include <iostream>
using namespace std;
const int MAXN = 100001;
int answers[MAXN];
class CitySys {
    int parent[MAXN];
    int sz[MAXN];
    int components;

public:
    CitySys(int n) {
        components=n;
        for (int i=1; i<=n; ++i) {
            parent[i]=i;
            sz[i]=1;
        }
    }

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }
        return parent[x]= find(parent[x]);
    }

    void unite(int a, int b) {
        int rootA=find(a);
        int rootB=find(b);

        if (rootA != rootB) {
            if (sz[rootA]<sz[rootB]) {
                int temp=rootA;
                rootA=rootB;
                rootB= temp;
            }
            parent[rootB] = rootA;
            sz[rootA]+=sz[rootB];
            components--; 
        }
    }
    int getComponents(){
        return components;
    }
};

int main() {
    int n, m;
    cin>>n>>m;
    CitySys country(n);
    for (int i=0; i<m; ++i) {
        int u, v;
        cin>>u>>v;
        country.unite(u, v);
        answers[i]= country.getComponents();
    }
    for (int i=0; i<m; ++i) {
        cout<<answers[i]<<endl;
    }
    return 0;
}