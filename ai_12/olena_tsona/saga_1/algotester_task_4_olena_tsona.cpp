#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    // 6. В коді використаний одновимірний масив: зберігає довжини всіх зібраних краваток
    double a[1000];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    double lo = 0;       
    double lmax = 1000000000;     
    
    for (int step = 0; step < 50; step++) {
        double mid = (lo + lmax) / 2;

        long long cnt = 0;
        for (int i = 0; i < n; i++) {
            cnt += (long long)(a[i] / mid);   
        }

        if (cnt >= m) {
            lo = mid;    
        } else {
            lmax = mid;    
        }
    }

    cout << fixed << setprecision(7) << lo << endl;

    return 0;
}