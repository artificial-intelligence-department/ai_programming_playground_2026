#include<cctype>
#include<cstdio>
#include<stdio.h>
#include<cstdlib>

using namespace std;

int main() {
    int n;
    scanf("%d",&n);
    char** name = new char*[n];
    char** Sname = new char*[n];
    for (int i = 0; i < n; i++) {
        name[i] = new char[20];
        scanf("%s",name[i]);

        Sname[i] = new char[20];
        scanf("%s",Sname[i]);

        
    }
    for (int i = 0; i < n;i++) {
        printf("%s\n",name[i]);
    }

    for (int i = 0; i < n;i++) {
        for (int j = 0;name[i][j] != '\0';j++) {
            if(j == 0) {
                name[i][j] = toupper(name[i][j]);
            }
            else{
                name[i][j] = tolower(name[i][j]);
            }
        }
        for (int j = 0;Sname[i][j] != '\0';j++) {
            if(j == 0) {
                Sname[i][j] = toupper(Sname[i][j]);
            }
            else{
                Sname[i][j] = tolower(Sname[i][j]);
            }
        }
        printf("%s %c.\n",Sname[i],name[i][0]);
    }
    int count = 0;
    for(int i = 0;i < n; i++) {
        bool t = false;
        for(int j = 0;j < n;j++) {
            if (i == j) {
                continue;
            }
            if(Sname[i] == Sname[j]) {
                t = true;
                break;
            }
        }
        if (!t) {
            count++;
        }
    }
    printf("%d\n",count);



    for (int i = 0; i < n;i++) {
        delete[] name[i];
        delete[] Sname[i];
    }
    delete[] name;
    delete[] Sname;
}