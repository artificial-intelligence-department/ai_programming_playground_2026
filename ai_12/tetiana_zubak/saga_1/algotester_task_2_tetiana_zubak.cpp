/*
Задача Algotester: Гра в дорозі
Зубак Тетяна
ШІ-12
*/
#include <cstdio>

double a[100001];

double mx(double x, double y) {
    return x > y ? x : y;
}

int main() {
    int n;
    scanf("%d", &n);
    double l = 0, r = 0, ans = 0;
    for(int i = 0; i < n; i++){
        scanf("%lf", &a[i]);
        if (i == 0 || a[i] < l) l = a[i];
        if (i == 0 || a[i] > r) r = a[i];
    }

    for(int it = 0; it < 70; it++){
        double m = (l + r) / 2, p = 0, q = 0, mp = 0, mq = 0;
        for (int i = 0; i < n; i++) {
            p = mx(0.0, p + a[i] - m);
            mp = mx(mp, p);
            q = mx(0.0, q - a[i] + m);
            mq = mx(mq, q);
        }
        ans = mx(mp, mq);
        if (mp > mq) l = m;
        else r = m;
    }

    printf("%lf\n", ans);
    return 0;
}