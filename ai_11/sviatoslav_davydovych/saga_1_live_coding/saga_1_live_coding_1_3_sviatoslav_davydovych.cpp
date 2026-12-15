#include <iostream>
#include <cstdio>

using namespace std;

void calc(char *row, int len, int &ans1, int &ans2){
    int c = 0;
    int max = 0;
    int cur = 0;
    for (int i = 0; i<len; i++){
        if (row[i]=='.') {
            c++;
            max++;
        } else max = 0;

        if (max>cur) cur = max;
    }

    ans1 = c;
    ans2 = cur;
}

int main(){
    int n, m;
    cin >> n >> m;

    char **arr = new char*[n];

    for (int i = 0; i<n; i++){
        arr[i] = new char[m];
    }

    float per = 0;
    for (int i = 0; i<n; i++){
        for (int j = 0; j<m; j++){
            char d;
            scanf(" %c", &c);
            if (d=='X') per++;
            arr[i][j] = d;
        }
    }
    per = per/n;

    int maxId = 0, maxLen = 0;
    for (int i = 0; i<n; i++){
        int a1, a2;
        calc(arr[i], m, a1, a2);
        if (a2>maxLen){
            maxId = i;
            maxLen = a2;
        }
        printf("%d %d\n", a1, a2);
    }
    pritnf("%f\n%d", per, maxId);
    
    for (int i = 0; i<n; i++){
        delete arr[i];
    }
    delete[] arr;

    return 0;
}