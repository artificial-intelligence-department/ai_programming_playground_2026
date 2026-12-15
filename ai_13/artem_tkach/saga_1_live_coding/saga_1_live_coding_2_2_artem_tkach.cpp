#include <iostream>

using namespace std;

int findLowest(int a, int b, int c) {
    if (a < b) {
        if (a < c) return a;
        else return c;
    } else if (b < c) return b;
    else return c;
}

int main() {
    int n;
    if (!(cin >> n)) {
        return 1;
    }

    int pr[n];
    int disc[n/3 + 1];
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> pr[i];
        sum += pr[i];
    }

    long long discSum = 0;

    for (int i = 0; i < n; i += 3) {
        if (i+2 < n) {
            disc[i/3] = findLowest(pr[i], pr[i+1], pr[i+2]);
            if (disc[i/3] > 10000) {disc[i/3] = 10000;}
            discSum += disc[i/3];
        } else continue;
    }

    cout << sum - discSum << "\n";
    cout << discSum << "\n";

    return 0;
}
