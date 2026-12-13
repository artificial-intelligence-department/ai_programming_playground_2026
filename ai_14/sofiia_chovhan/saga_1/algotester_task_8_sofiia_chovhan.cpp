/*Saga 1 Al Task 8 Прямокутник і точки
Sofiia Chovhan AI-14 */
#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Point {
    long long x;
    long long y;
};

Point p[200000];

bool compare(Point a, Point b) {
    return a.x < b.x;
}

long long solve(int k) {
    sort(p, p + k, compare);

    long long maximum = 0;

    for (int i = 0; i < k; i++) {
        maximum = max(maximum, p[i].y);
    }

    long long answer = maximum * maximum;
    answer = min(answer, p[k - 1].x * p[k - 1].x);

    for (int i = k - 1; i >= 0; i--) {
        long long x = p[i].x;
        long long y = 0;

        if (i == k - 1) {
            maximum = 0;
        }

        y = maximum;

        answer = min(answer, x * x + y * y);

        maximum = max(maximum, p[i].y);
    }

    return answer;
}

int main() {
    long long n, m;
    int k;

    cin >> n >> m >> k;

    for (int i = 0; i < k; i++) {
        cin >> p[i].x >> p[i].y;
    }

    long long answer = solve(k);

    for (int i = 0; i < k; i++) {
        p[i].x = n - p[i].x;
    }

    answer = min(answer, solve(k));

    for (int i = 0; i < k; i++) {
        p[i].y = m - p[i].y;
    }

    answer = min(answer, solve(k));

    for (int i = 0; i < k; i++) {
        p[i].x = n - p[i].x;
    }

    answer = min(answer, solve(k));

    cout << fixed << setprecision(10)
         << sqrt((long double)answer) << endl;

    return 0;
}