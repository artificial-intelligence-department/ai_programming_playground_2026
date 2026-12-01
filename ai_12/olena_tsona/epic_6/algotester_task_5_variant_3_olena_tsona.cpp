#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

int a[1001][1001];   

int main() {
    int n, m, x, y;
    cin >> n >> m;
    cin >> x >> y;

    int maxDist = 0;

    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            a[i][j] = abs(i - x) + abs(j - y);
            if (a[i][j] > maxDist) {
                maxDist = a[i][j];
            }
        }
    }

    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            a[i][j] = maxDist - a[i][j];
        }
    }

    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (j > 1) printf(" ");
            printf("%d", a[i][j]);
        }
        printf("\n");
    }

    return 0;
}