#include <iostream>
using namespace std;

int main() {
    cout.setf(ios::fixed);
    cout.precision(4);
    double x;
    double terms[10];
    double y = 0;
    double power = 1;
    cout << "Введіть x > ";
    cin >> x;
    for (int i = 1; i <= 10; i++) {
        power = power * x;
        terms[i - 1] = power / i;
        y = y + terms[i - 1];
        cout << "i = " << i << ", x^i / i = " << terms[i - 1] << endl;
    }
    cout << "y = " << y << endl;
    return 0;
}
