#include <iostream>

using namespace std;

void normalise_case(char* str) {
    if (str == nullptr || str[0] == '\0') return;
    if (str[0] >= 'a' && str[0] <= 'z') str[0] -= 32;
    for (int i = 1; str[i] != '\0'; ++i) {
        if (str[i] >= 'A' && str[i] <= 'Z') str[i] += 32;
    }
}

int main() {
    int n = 0, count = 0;
    if (scanf("%d", &n) != 1 || n <= 0 || n > 100) {
        return 0;
    }
    char** names = new char*[n];
    char** surnames = new char*[n];

    for (int i = 0; i < n; i++) {
        names[i] = new char[21];
        surnames[i] = new char[21];
        if (scanf("%20s %20s", names[i], surnames[i]) != 2) return 0;
        if (i != 0 && surnames[i] != surnames[i-1]) count++;
        normalise_case(surnames[i]);
        normalise_case(names[i]);
    }

    for (int i = 0; i < n; i++) {
        printf("%s %c.\n", surnames[i], names[i][0]);
    }

    printf("%d\n", count);

    for (int i = 0; i < n; i++) {
        delete[] names[i];
        delete[] surnames[i];
    }
    delete[] names;
    delete[] surnames;
    return 0;
}