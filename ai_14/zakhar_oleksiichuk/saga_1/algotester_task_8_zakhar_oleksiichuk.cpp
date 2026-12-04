#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    int X, Y, n, k;
    cin >> X >> Y >> n >> k;
    
    long long distSq[n];
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        long long dx = X-x;
        long long dy = Y - y;
        long long dist = dx*dx + dy*dy;
        distSq[i] = dist;
        
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (distSq[j] > distSq[j+1]) {
                long long temp = distSq[j];
                distSq[j] = distSq[j+1];
                distSq[j+1] = temp;
            }
        }
    }
    // Критерій 2: в коді використана як мінімум одна дійсна змінна
    float r = sqrt((float)distSq[k-1]);
    cout << fixed << setprecision(6) << r << "\n";
    return 0;
    
}