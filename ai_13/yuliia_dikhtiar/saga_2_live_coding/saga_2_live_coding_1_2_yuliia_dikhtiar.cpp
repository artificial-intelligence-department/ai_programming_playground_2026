#include <cstdio>

int get_dose (int day, int a, int b, int M) {
    if (day == 1) return a;
    if (day == 2) return b;
    int sum_prev = get_dose (day - 1, a, b, M) + get_dose (day - 2, a, b, M);
    if (sum_prev > M) {
        return M;
    }
    return sum_prev;
}

int main() {

    int a = 0;
    int b = 0;
    int M = 0;
    int n = 0;
    if (scanf("%d %d %d %d", &a, &b, &M, &n)!= 4) {
        return 1;
    }

    if (a < 1 || b < 1 || M < 1 || a > 1000 || b > 1000 || M > 1000 || n < 1 || n > 30) {
        return 1;
    }

    int total_tabl = 0;
    int first_m_day = 0;

    for (int i = 1; i <= n; i++) {
        int dose = get_dose(i, a, b, M);
        total_tabl += dose;
        if (dose == M && first_m_day == 0) {
            first_m_day = i;
        }
    }

    printf("%d\n", get_dose(n, a, b, M));
    printf("%d\n", total_tabl);
    printf("%d\n", first_m_day);

    return 0;
}