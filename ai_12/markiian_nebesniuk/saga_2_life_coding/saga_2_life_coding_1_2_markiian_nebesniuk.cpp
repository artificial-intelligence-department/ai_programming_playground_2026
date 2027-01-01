#include <iostream>
using namespace std;

int add(int a, int b, int day, int M) {
    if (day == 1) return a;
    if (day == 2) return b;

    int sum = add(a, b, day - 1, M) +  add(a, b, day - 2, M);
    if (sum > M) return M;
    return sum;
}

int main() {
    int a;
    int b;
    int M;
    int n;

    cin >> a >> b >> M >> n;

    if (a < 1) return 1;
    if (b < 1) return 1;
    if (a > M) return 1;
    if (b > M) return 1;
    if (M > 1000) return 1;
    if (n > 30 || n < 1) return 1;

    int Total = 0;
    int lastDose = 0;
    int firstDay = 0;

    for (int day = 1; day <= n; day++) {
        int c = add(a, b, day, M);
        Total += c;

        if (c == M && firstDay == 0) firstDay = day;
        if (day == n) lastDose = c;
    }

    cout << lastDose << endl;
    cout << Total << endl;
    cout << firstDay << endl;

    return 0;
}