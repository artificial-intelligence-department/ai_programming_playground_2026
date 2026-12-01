#include <cstdio>

const int M = 10002;

short d[M][M];

int main() {
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        d[x1][y1]++;
        d[x2][y1]--;
        d[x1][y2]--;
        d[x2][y2]++;
    }

    long long area = 0;
    for (int x = 0; x < M; x++) {
        for (int y = 0; y < M; y++) {
            int up   = (x > 0) ? d[x - 1][y] : 0;
            int left = (y > 0) ? d[x][y - 1] : 0;
            int diag = (x > 0 && y > 0) ? d[x - 1][y - 1] : 0;
            d[x][y] = d[x][y] + up + left - diag;
            if (d[x][y] > 0) area++;
        }
    }

    printf("%lld\n", area);
    return 0;
}