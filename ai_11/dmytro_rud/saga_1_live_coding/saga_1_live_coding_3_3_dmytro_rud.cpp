#include <cctype>
#include <cstdio>

using namespace std;

int main() {
    char *s = new char[1000];
    if (!(fgets(s,sizeof(s),stdin))) {
        printf("error \n");
    }
    int words = 0;
    for (int i = 0; s[i] != '\0';i++) {
        if (isalpha(s[i])) {
            words = 1;
        }
    }
    for (int i = 0; s[i] != '\0';i++) {
        if (s[i] == ',') {
            words += 1;
        }
    }
    int ind;
    int maxind = 0;
    int size = 0;
    int maxSize = 0;
    printf("%d\n",words);
    int n = 1;
    for (int i = 0; s[i] != '\0';i++) {
        if (isalpha(s[i])) {
            if (i == 0 || s[i-1] == ',') {
                printf("%d. %c",n,toupper(s[i]));
                ind = i;
                size++;
            }
            else {
                printf("%c", tolower(s[i]));
                size++;
            }
        }
        if (s[i] == ',') {
            printf("\n");
            if (size > maxSize) {
                maxSize = size;
                maxind = ind;
                size = 0;
            }
        }
        if (isspace(s[i])) {
            printf(" ");
            size ++;
        }
        else {
            printf("error\n");
            return 1;
        }

    }
    printf("\n");
    maxSize = size;
    maxind = ind;
    for (int i = ind; i < ind + maxSize; i++) {
        if (isalpha(s[i])){
            if (i == ind) {
                printf("%c",toupper(s[i]));
            }
            else printf("%c",tolower(s[i]));
        }
        else if (isspace(s[i])) {
            printf(" ");
        }
        printf("\n");
    }


}