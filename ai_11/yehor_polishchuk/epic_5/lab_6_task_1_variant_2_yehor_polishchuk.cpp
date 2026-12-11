#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

int main() {
    cout << "Введіть слова, що починаються з цифри:\n";
    char s[300];
    fgets(s, sizeof(s), stdin);

    int len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[--len] = '\0';
    if (len > 0 && s[len - 1] == '.') s[--len] = '\0';

    char words[130][256];
    int cnt = 0;

    char *p = strtok(s, " ");
    while (p != NULL) {
        if (p[0] >= '0' && p[0] <= '9') {
            strcpy(words[cnt++], p);
        }
        p = strtok(NULL, " ");
    }

    for (int i = 0; i < cnt - 1; i++) {
        for (int j = 0; j < cnt - 1 - i; j++) {
            if (strcmp(words[j], words[j + 1]) < 0) {
                char tmp[256];
                strcpy(tmp, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], tmp);
            }
        }
    }

    for (int i = 0; i < cnt; i++) {
        cout << words[i] << " ";
    }
    cout << "\n";

    return 0;
}