#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;

int main() {
    int n, m, x, y;
    scanf("%d %d %d %d", &n, &m, &x, &y);

    int peak = max(x - 1, n - x) + max(y - 1, m - y);

    for (int i {1}; i <= n; i++) {
        for (int j {1}; j <= m; j++) {
            if (j > 1) printf(" ");
            printf("%d", peak - abs(i - x) - abs(j - y));
        }
        printf("\n");
    }
}