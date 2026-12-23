#include <cstdio>
#include <cctype>
#include <cstring>

using namespace std;

void look(char *s){
    s[0] = toupper(s[0]);
    for (int i = 1; s[i]!='\0'; ++i){
        s[i] = tolower(s[i]);
    }
    return;
}

int main(){
    int n;
    scanf("%d", &n);
    if (n<1 || n>100){
        return 1;
    }

    char **names = new char*[n];
    char **surnames = new char*[n];
    for (int i = 0; i<n; i++){
        names[i] = new char[21];
        surnames[i] = new char[21];
        scanf("%20s %20s", names[i], surnames[i]);

        look(names[i]);
        look(surnames[i]);
    }
    
    for (int i = 0; i<n; i++){
        printf("%s %c.\n", surnames[i], names[i][0]);
    }

    int unique = 0;
    for (int i = 0; i<n; i++){
        bool seen = false;
        if (i>0){
            for (int j = i-1; j<i; j++){
                if (strcmp(surnames[i], surnames[j])==0){
                    seen = true;
                }
            }
        }
        if (seen == false) unique++;
    }

    printf("%d\n", unique);


    for (int i = 0; i<n; i++){
        delete[] names[i];
        delete[] surnames[i];
    }
    delete[] names;
    delete[] surnames;

    return 0;
}