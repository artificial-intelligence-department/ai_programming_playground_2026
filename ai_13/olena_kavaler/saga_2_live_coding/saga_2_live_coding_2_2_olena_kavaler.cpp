#include <iostream>
using namespace std;

int main() {

    int n, L;
    if (!(cin >> n >> L)) {
        return 1;
    }

    if (n < 1 || n > 2000 || L < 1) {
        return 1;
    }

    int t[2000];
    for (int i = 0; i < n; i++) {
        if (!(cin >> t[i])) {
            return 1;
        }
    }

    int bestCount = 0;
    int bestStart = 0;
    int bestSum = 0;

    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum = sum + t[j];
            if (sum > L) {
                break;
            }
            int count = j - i + 1;
            if (count > bestCount) {
                bestCount = count;
                bestStart = i + 1;
                bestSum = sum;
            }
        }
    }

    cout << bestCount << " " << bestStart << endl;
    cout << bestSum << endl;



    return 0;
}