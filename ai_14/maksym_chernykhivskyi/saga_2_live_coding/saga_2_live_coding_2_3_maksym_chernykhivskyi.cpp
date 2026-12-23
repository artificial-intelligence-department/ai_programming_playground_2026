#include <cstdio>
#include <cstring>

using namespace std;

int main() {
    // Не працює
    int n;
    if (!(scanf("%d", &n)) || n < 1 || n > 100) {
        printf("Помилка введення даних\n");
        return 0;
    }

    char **list = new char*[n];
    for (int i = 0; i < n; i++) {
        char *name = new char[21];
        char *surname = new char[21];
        if (!(scanf("%s %s", name, surname)) || strlen(name) > 21 || strlen(surname) > 21) {
            printf("Помилка введення даних\n");
            return 0;
        }
        strcpy(list[i], name);
        list[i][(strlen(name))] = ' '; 
        strcpy(list[i], surname);
        printf("%s", list[i]);
        delete[] name;
        delete[] surname;
    }

    delete[] list;
    for (int i = 0; i < n; i++) {
        delete[] list[i];
    }
    return 0;
}