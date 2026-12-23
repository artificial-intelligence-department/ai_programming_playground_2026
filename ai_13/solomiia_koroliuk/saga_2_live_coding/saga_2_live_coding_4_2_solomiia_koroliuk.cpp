#include <iostream>

using namespace std;

long long f(long long x);

int main(){

    int n;
    long long start_p;
    if (!(cin >> n >> start_p)) return 0;

    long long* coords = new long long[n + 1];
    bool* visited = new bool[n + 1];

    for (int i = 1; i <= n; i++){
        cin >> coords[i];
        visited[i]  =false;
    }

    long long curent_pos = start_p;
    long long total_dist = 0;

    for (int step = 0; step < n; step++){
        int best_idx = -1;
        long long min_dist = - 1;

        for (int i = 1; i <= n; i++){
            if (!visited[i]){
                long long dist = f(coords[i] - curent_pos);
                if (best_idx == -1 || dist < min_dist || (dist == min_dist && i < best_idx)){
                    min_dist = dist;
                    best_idx = i;
                }
            }
        }

        visited[best_idx] = true;
        total_dist += min_dist;
        curent_pos = coords[best_idx];

        if (step > 0) cout << " ";
        cout << best_idx;

    }
    cout << "\n";
    cout << total_dist << "\n";

    delete[] coords;
    delete[] visited;

    return 0;
}

long long f(long long x){
    if (x < 0) return -x;
    else return x;
}