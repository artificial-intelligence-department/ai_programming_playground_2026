#include <iostream>
#include <cmath>

using namespace std;

// 17. Вказівник використаний для передачі адреси змінної у функцію та запису обчисленого радіуса напряму в пам'ять
void calculateMinRadius(int n, int r, double* result) {
    *result = r / sqrt((double)n);
}

int main() {
    int n, r;
    cin >> n >> r;

    double minRadius = 0.0;
    calculateMinRadius(n, r, &minRadius);

    cout << minRadius << endl;

    return 0;
}
