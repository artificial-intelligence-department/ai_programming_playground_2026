#include <cstdio>

const int MAXN = 100012;

struct Column {
    bool lifted; 
};

Column col[MAXN + 2];

int main() {
    int n, p;
    scanf("%d", &n);

    static int x[MAXN];
    for (int i = 1; i <= n; i++) {
        scanf("%d", &x[i]);
    }
    scanf("%d", &p);

    col[p].lifted = true;
    int count = 0;

    for (int i = 1; i <= n; i++) {
        int a = x[i];
        int b = a + 1;

        if (col[a].lifted || col[b].lifted) {
            count++;
            col[a].lifted = true;
            col[b].lifted = true;
        }
    }

    printf("%d\n", count);
    return 0;
}