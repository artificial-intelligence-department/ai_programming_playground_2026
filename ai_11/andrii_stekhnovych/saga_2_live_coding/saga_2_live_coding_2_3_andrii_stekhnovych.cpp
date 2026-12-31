#include <iostream>
#include <cstring>
using namespace std;
void registerChanges (char* from, char* to) {
    int len = strlen(from);
    for(int i =0; i<len; i++) {
        if (i==0) {
            from[i]=toupper(from[i]);
        } else {
            from[i]=tolower(from[i]);
        }
    }
    strcpy(to, from);
    return;
}
int main() {
    int n;
    cin >> n;
    char** surnames = new char*[n];
    char** names = new char*[n];
    for (int i =0; i<n; i++) {
        surnames[i] = new char[21];
        names[i] = new char[21];
    }
    for (int i =0; i<n; i++) {
        char tmp_name[21];
        char tmp_surname[21];
        scanf("%s %s", tmp_name, tmp_surname);
        registerChanges(tmp_surname, surnames[i]);
        strcpy(names[i], tmp_name);
    }
    for (int i =0; i<n ;i++) {
        printf ("%s %c.\n", surnames[i], toupper(names[i][0]));
    }
    int total_q=0;
    for (int i =0; i<n; i++) {
        int quantity=0;
        for (int j =0; j<n; j++) {
            if (i==j) {
                continue;
            }
            if(strcmp(surnames[i], ".")==0) {
                break;
            }
            if (strcmp(surnames[i], surnames[j])==0) {
                strcpy(surnames[j], ".");
                quantity++;
            }
            
        }
        if(quantity==0) {
             total_q++;
        }
       
    
    }
    printf("%d\n", total_q);
    for (int i =0; i<n; i++) {
        delete[] surnames[i];
        delete[] names[i];
    }
    delete[] surnames;
    delete[] names;
    surnames = nullptr;
    names = nullptr;
    return 0;
}