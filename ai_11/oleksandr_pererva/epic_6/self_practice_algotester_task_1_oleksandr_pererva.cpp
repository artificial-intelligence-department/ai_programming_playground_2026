/*
Дороги і міста
Перерва Олександр
ШІ-11
*/
#include <iostream>

using namespace std;

struct Cities{
    int count;
    int comp;
    int *next;
    int *size;
};

void createCities(Cities &cities, int n){
    cities.count = n;
    cities.comp = n;
    cities.next = new int[n + 1];
    cities.size = new int[n + 1];
    for(int i = 1; i <= n; i++){
        cities.next[i] = i;
        cities.size[i] = 1;
    }
}

void destroyCities(Cities &cities){
    delete[] cities.next;
    delete[] cities.size;
    cities.next = nullptr;
    cities.size = nullptr;
    cities.count = 0;
    cities.comp = 0;
}

int find(Cities &cities, int v){
    int first_a = v;
    while(cities.next[first_a] != first_a){
        first_a = cities.next[first_a];
    }
    while(cities.next[v] != first_a){
        int k = cities.next[v];
        cities.next[v] = first_a;
        v = k;
    }
    return first_a;
}

void build(Cities &cities, int a, int b){
    int x = find(cities, a);
    int y = find(cities, b);
    if(x == y) return;
    if(cities.size[x] < cities.size[y]){
        int k = x;
        x = y;
        y = k;
    }
    cities.next[y] = x;
    cities.size[x] += cities.size[y];
    cities.comp--;
}

int main(){
    int n, m;
    cin>>n>>m;
    Cities cities;
    createCities(cities, n);
    for(int i = 0; i < m; i++){
        int a, b;
        cin>>a>>b;
        build(cities, a, b);
        cout<<cities.comp<<'\n';
    }
    destroyCities(cities);
}