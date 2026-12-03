#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n, m, x, y;
    cin >> n >> m;
    cin >> x >> y;
    int maxDist = max(x - 1, n - x) + max(y - 1, m - y);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int dist = abs(i - x) + abs(j - y);
            cout << maxDist - dist << " ";
        }
        cout << endl;
    }
    return 0;
}