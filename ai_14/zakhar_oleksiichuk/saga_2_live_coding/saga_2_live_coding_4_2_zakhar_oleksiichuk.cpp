#include <iostream>

using namespace std;

int main() {
    int n, p;
    if (!(cin >> n >> p)) {
        cout << "Invalid input\n";
        return 0;
    }

    if (n < 1 || n > 1000 || p < 0 || p > 1000000) {
        cout << "Invalid input\n";
        return 0;
    }

    int x[1000];
    bool visited[1000] = {false};

    for (int i = 0; i < n; i++) {
        if (!(cin >> x[i])) {
            cout << "Invalid input\n";
            return 0;
        }
        if (x[i] < 0 || x[i] > 1000000) {
            cout << "Invalid input\n";
            return 0;
        }
    }

    int current = p;
    int totalD = 0;

    for (int i = 0; i < n; i++){
        int leastDist = 0;
        int leastInd = -1;

        for (int j = 0; j < n; j++) {
            if (visited[j]) continue;
            int dist = x[j] - current;
            if (dist < 0) dist = -dist;

            if (dist < leastDist || leastInd == -1) {
                leastDist = dist;
                leastInd = j;
            }
        }
        visited[leastInd] = true;
        current = x[leastInd];
        totalD += leastDist;

        cout << (leastInd+1) << " ";   
    }
    cout << endl;
    cout << totalD << endl;
    return 0;
}