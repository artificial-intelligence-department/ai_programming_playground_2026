// variant 24

#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double y;
    int count = 0;

    for (double x = 0.3; x <= 5; x += 0.1) {
        y = cos(pow(x, 2)) * exp(-x);

        if (y < 0) {
            count++;
        }
    }

    cout << "Кількість разів: " << count << endl;

    return 0;
}
