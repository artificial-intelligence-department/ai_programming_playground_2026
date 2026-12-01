#include <cstdio>

struct Plank {
    char safe;
    int rico_time;
    int kowalski_time; 
};

int main() {
    int n, a, b;
    scanf("%d %d %d", &n, &a, &b);

    a--;
    b--;

    Plank *bridge = new Plank[n];
    char *s = new char[n + 1];
    scanf("%s", s);

    for (int i = 0; i < n; i++) {
        bridge[i].safe = s[i];
        bridge[i].rico_time = -1;
        bridge[i].kowalski_time = -1;
    }

    bridge[a].rico_time = 0;
    for (int i = a + 4, steps = 1; i < n && bridge[i].safe == '1'; i += 4, steps++) {
        bridge[i].rico_time = steps;
    }
    for (int i = a - 4, steps = 1; i >= 0 && bridge[i].safe == '1'; i -= 4, steps++) {
        bridge[i].rico_time = steps;
    }

    bridge[b].kowalski_time = 0;
    for (int i = b + 7, steps = 1; i < n && bridge[i].safe == '1'; i += 7, steps++) {
        bridge[i].kowalski_time = steps;
    }
    for (int i = b - 7, steps = 1; i >= 0 && bridge[i].safe == '1'; i -= 7, steps++) {
        bridge[i].kowalski_time = steps;
    }

    int min_time = -1;
    for (int i = 0; i < n; i++) {
        if (bridge[i].rico_time != -1 && bridge[i].kowalski_time != -1) {
            int total = bridge[i].rico_time + bridge[i].kowalski_time;
            if (min_time == -1 || total < min_time) {
                min_time = total;
            }
        }
    }

    printf("%d\n", min_time);

    delete[] s;
    delete[] bridge;
    return 0;
}