#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main(){
    int n, r;
    cin >> n >> r;

    // вимога 14: математичні операції та функція sqrt з <cmath>
    double min = r / sqrt(n);

    cout << fixed << setprecision(6) << min;
    return 0;
}
