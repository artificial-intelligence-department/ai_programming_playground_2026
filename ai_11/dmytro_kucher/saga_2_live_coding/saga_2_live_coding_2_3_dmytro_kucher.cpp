#include <cstdio>
#include <cctype>
#include <cstring>

int main () {

    int n;
    if (scanf("%d", &n) != 1 || n<1 || n>100) {
        printf("Error!\n");
        return 1;
    }

    char** list = new char*[n];
    for (int i = 0; i<n; i++) {
        list[i] = new char[42];
    }

    for (int i = 0; i<n; i++) {
        fgets(list[i], sizeof(list[i]), stdin);
        list[i][strcspn(list[i], "\n")] = '\0';
    }

    char* names = new char[n];
    for (int i = 0; i<n; i++) {
        names[i] = toupper(list[i][0]);
    }

    char** surnames = new char*[n];
    for (int i = 0; i<n; i++) {
        
        char* p = strtok(list[i], " "); //тут потрібно розбити прізвища в окремий двовимірний динамічний масив символів
        p = strtok(nullptr, "\0");
        surnames[i] = p;
        
        for (int j = 0; surnames[i][j] != '\0'; j++) {
            if (j == 0) surnames[i][j] = toupper(surnames[i][j]);
            else surnames[i][j] = tolower(surnames[i][j]);
        }
    }

    for (int i = 0; i<n; i++) {
        printf("%s %c.\n", surnames[i], names[i]);
    }







    for (int i = 0; i<n; i++) {
        delete[] list[i];
        delete[] surnames[i];
    }
    delete[] names;
    delete[] surnames;
    delete[] list;
    list = nullptr;
    names = nullptr;
    surnames = nullptr;

    return 0;
}