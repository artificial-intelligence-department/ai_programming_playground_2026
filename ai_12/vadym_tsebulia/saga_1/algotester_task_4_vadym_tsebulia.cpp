#include <iostream>
#include <vector>
using namespace std;

const int INF = 1000000000;
int n, m, w;
vector<int> eu, ev, len;

int shortest(){
    vector<int> dist(n + 1, INF);
    vector<bool> used(n + 1, false);
    dist[1] = 0;
    for (int step = 0; step < n; step++){
        int v = -1;
        for (int i = 1; i <= n; i++){
            if (!used[i] && (v == -1 || dist[i] < dist[v])) v = i;
        }
        used[v] = true;
        for (int i = 0; i < m; i++){
            if (eu[i] == v && dist[v] + len[i] < dist[ev[i]]) dist[ev[i]] = dist[v] + len[i];
            if (ev[i] == v && dist[v] + len[i] < dist[eu[i]]) dist[eu[i]] = dist[v] + len[i];
        }
    }
    return dist[n];
}

int main(){
    cin >> n >> m >> w;
    eu.resize(m); ev.resize(m); len.resize(m);
    vector<bool> unknown(m, false);
    for (int i = 0; i < m; i++){
        cin >> eu[i] >> ev[i] >> len[i];
        if (len[i] == -1){
            unknown[i] = true;
            len[i] = 1;
        }
    }

    for (int i = 0; i < m; i++){
        if (!unknown[i]) continue;
        int d = shortest();
        if (d < w) len[i] += w - d;
    }

    if (shortest() != w){
        cout << -1 << endl;
        return 0;
    }
    for (int i = 0; i < m; i++) cout << len[i] << "\n";
    return 0;
}