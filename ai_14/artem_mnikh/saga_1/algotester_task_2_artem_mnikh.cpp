#include <iostream>

using namespace std;

int main() {
    long long x;
    cin >> x;

    int steps = 0;
    while (x > 0) {
        if (x % 2 == 0) {
            x /= 2;
        } else {
            steps++;
            if (x == 1 || x % 4 == 1) {
                x -= 1;
            } else {
                x += 1;
            }
            x /= 2;
        }
    }

    cout << steps;
    return 0;
}