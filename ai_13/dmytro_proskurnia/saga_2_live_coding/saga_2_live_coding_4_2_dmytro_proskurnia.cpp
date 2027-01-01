#include <iostream>
#include <cmath>
using namespace std;

const int INF = 2e9;

void zBogom() {
    int n, p; cin >> n >> p;
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int* visited = new int[n];
    for (int i = 0; i < n; i++) { visited[i] = -1; }
    int totaldist = 0;
    for (int i = 0; i < n; i++) {
        int cord = -1, min_d = INF, min_i = -1;
        for (int j = 0; j < n; j++) {
            if (visited[j] != -1) continue;
            if (abs(p - arr[j]) < min_d) { min_d = abs(p - arr[j]); min_i = j; cord = arr[j]; }
        }

        visited[min_i] = i + 1;
        p = cord;
        totaldist += min_d;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (visited[j] == i + 1) cout << j + 1 << " ";
        }
    }

    cout << "\n" << totaldist << "\n";
}

int main() {
    int t = 1;
    while (t--) {
        zBogom();
    }

    return 0;
}