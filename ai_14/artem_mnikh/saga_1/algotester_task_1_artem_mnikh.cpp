// 191
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    double n, r;
    cin >> n >> r;
    cout << fixed << setprecision(5) << r / sqrt(n);
    return 0;
}
