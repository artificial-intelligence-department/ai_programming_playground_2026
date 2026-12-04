// Гори акумуляторів
#include <iostream>

using namespace std;

const int MAX_N = 100005;

// Акумулятор шириною 2 займає два сусідні стовпці: left і right
struct Battery {
    int left;
    int right;
};

Battery arr[MAX_N];
bool lifted[MAX_N];

int main() {


    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        arr[i].left = x;
        arr[i].right = x + 1;
    }

    int p;
    cin >> p;

    // Платформа p починає рухатись вгору
    lifted[p] = true;

    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (lifted[arr[i].left] || lifted[arr[i].right]) {
            ans++;
            lifted[arr[i].left] = true;
            lifted[arr[i].right] = true;
        }
    }

    cout << ans << endl;
    return 0;
}