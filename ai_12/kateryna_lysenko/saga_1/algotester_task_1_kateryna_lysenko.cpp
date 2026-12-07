#include <iostream>
#include <cmath>
using namespace std;

const int MAX_N = 100000;

struct Corner {
    long long len2;
    long long dot;
    long long cross;
};

// 7. Двовимірні масиви зберігають координати x та y точок обох мап
long long mapA[MAX_N][2];
long long mapB[MAX_N][2];

Corner a[MAX_N];
Corner b[MAX_N];
int pi[MAX_N];

bool same(const Corner *p, const Corner *q) {
    return p->len2 == q->len2 && p->dot == q->dot && p->cross == q->cross;
}

int step(const Corner *c, int j) {
    if (same(&b[j], c)) return j + 1;
    if (j == 0) return 0;
    return step(c, pi[j - 1]);
}

void build(long long pts[][2], Corner *res, int n) {
    int i = 0;
    while (i < n) {
        int next = (i + 1) % n;
        int after = (i + 2) % n;

        long long ux = pts[next][0] - pts[i][0];
        long long uy = pts[next][1] - pts[i][1];
        long long vx = pts[after][0] - pts[next][0];
        long long vy = pts[after][1] - pts[next][1];

        res[i].len2 = ux * ux + uy * uy;
        res[i].dot = ux * vx + uy * vy;
        res[i].cross = ux * vy - uy * vx;
        i++;
    }
}

int main() {
    int n;

    do {
        if (!(cin >> n)) return 0;
    } while (n < 3 || n > MAX_N);

    for (int i = 0; i < n; i++) cin >> mapA[i][0] >> mapA[i][1];
    for (int i = 0; i < n; i++) cin >> mapB[i][0] >> mapB[i][1];

    build(mapA, a, n);
    build(mapB, b, n);

    for (int i = 1, j = 0; i < n; i++) {
        j = step(&b[i], j);
        pi[i] = j;
    }

    int answer = 1;
    for (int i = 0, j = 0; i < 2 * n - 1; i++) {
        j = step(&a[i % n], j);

        if (j < n) continue;

        answer = i - n + 2;
        break;
    }

    double perimeter = 0;
    for (int i = 0; i < n; i++) {
        perimeter += sqrt((double)a[i].len2);
    }

    float average = perimeter / n;

    cout << answer << endl;

    cerr << "Perimeter: " << perimeter << endl;
    cerr << "Average side: " << average << endl;

    return 0;
}