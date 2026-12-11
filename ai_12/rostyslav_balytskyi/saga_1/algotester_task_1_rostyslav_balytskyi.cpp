#include <iostream> 
#include <iomanip>
#include <cmath>
#include <algorithm>
using namespace std;
 
int main() {
    // Критерій 1: цілочисельні змінні n і k зберігають кількість точок та потрібну кількість спостережень
    int n, k;
    long long X, Y;
    long long d2[100];
 
    cin >> X >> Y >> n >> k;
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        d2[i] = (x - X) * (x - X) + (y - Y) * (y - Y);
    }
    sort(d2, d2 + n);
    cout << fixed << setprecision(8) << sqrt((double)d2[k - 1]) << endl;
    return 0;
}