// Self Practice (Algotester) - задача «Будинок з привидами»
// кожен привид - структура з назвою і масивом із трьох доказів

#include <cstdio>
#include <cstring>

const int GHOSTS = 24;
const int WORD = 32;

struct Ghost {
    char name[WORD];
    char evidence[3][WORD];
};

// чи залишає привид доказ з такою назвою
bool hasEvidence(const Ghost &g, const char *ev) {
    for (int i = 0; i < 3; i++) {
        if (strcmp(g.evidence[i], ev) == 0) {
            return true;
        }
    }
    return false;
}

// привид підходить, якщо в нього є всі знайдені докази
bool matches(const Ghost &g, char found[][WORD], int k) {
    for (int i = 0; i < k; i++) {
        if (!hasEvidence(g, found[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    Ghost ghosts[GHOSTS];
    for (int i = 0; i < GHOSTS; i++) {
        if (scanf("%31s %31s %31s %31s", ghosts[i].name, ghosts[i].evidence[0],
                  ghosts[i].evidence[1], ghosts[i].evidence[2]) != 4) {
            return 0;
        }
    }
    int k = 0;
    if (scanf("%d", &k) != 1) {
        k = 0;
    }
    char found[3][WORD];
    for (int i = 0; i < k; i++) {
        if (scanf("%31s", found[i]) != 1) {
            return 0;
        }
    }
    int count = 0;
    for (int i = 0; i < GHOSTS; i++) {
        if (matches(ghosts[i], found, k)) {
            count++;
        }
    }
    printf("%d\n", count);
    return 0;
}
