#include <iostream>

using namespace std;



struct TREE {
    int tree[262144] = {};

    void update(int n, int l, int r, int i, int d) {
        if (l == r) {
            tree[n] += d;
            return;
        }
        int m = (l+r)/2;
        if (i >= l && i <= m) {
            update (2*n, l, m, i, d);
        }
        else {
            update (2*n + 1, m+1, r, i, d);
        }
        tree[n] = tree[2*n] + tree[2*n+1];
    }
    
    int sum(int x, int n, int l, int r) {
        if (l == r) {
            return l;
        }
        int m = (l+r)/2;
        if (tree[2*n] > x) {
            return sum(x, 2*n, l, m);
        }
        else if (tree[2*n+1] + tree[2*n] > x) {
            return sum(x - tree[2*n], 2*n+1, m+1, r);
        }
        else return r+1;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    int a[n];
    int stepiny = 1;
    while (stepiny < n) stepiny *= 2;
    for (int i = 0; i < n; i++) cin >> a[i];
    TREE t;
    for (int i = 0; i < n; i++) {
        t.update(1, 0, stepiny-1, i, a[i]);
    }
    if (stepiny != n) {
        t.update(1, 0, stepiny-1, n, 1e9+1);
    }
    int option;
    while (m--) {
        cin >> option;
        switch(option) {
            case 1: {
                int x;
                cin >> x;
                cout << t.sum(x, 1, 0, stepiny - 1) << "\n";
                break;
            }
            case 2: {
                int i, d;
                cin >> i >> d;
                t.update(1, 0, stepiny - 1, i - 1, d);
                break;
            }
        }
    }
}