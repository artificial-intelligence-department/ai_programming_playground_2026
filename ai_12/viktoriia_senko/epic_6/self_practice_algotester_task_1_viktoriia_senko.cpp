//Задача №0756 "Яблука"
#include <iostream>
using namespace std;
const int Max= 2000;
int main() {
    int n;
    cin >> n;
    long long a[Max], c[Max], minCost[Max];
    for (int i=0; i<n; i++) {
        cin >> a[i];
    }
    long long b;
    cin >> b;
    for (int i=0; i<n; i++) {
        cin >> c[i];
        minCost[i] = c[i];
    }
    long long answer = -1;
    for (int k=0; k<n; k++) {
        long long total = (long long)k*b;
        for (int i=0; i<n; i++) {
            int pos = (i+k) % n;
            if (c[pos] < minCost[i]) {
                minCost[i] = c[pos];
            }
            total += a[i]*minCost[i];
        }
        if (answer == -1 || total < answer) {
            answer = total;
        }
    }
    cout << answer <<endl;
    return 0;
}