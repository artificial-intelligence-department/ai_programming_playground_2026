#include <iostream>
#include <climits>

using namespace std;

int main() {
    int n; cin >> n;
    int min = INT_MAX;
    int max = 0;

    for (int i = 0; i < n; ++i) {
        int a; cin >> a;
        if (a < min) min = a;
        if (a > max) max = a;
    }

    cout << max - min;
    return 0;
}