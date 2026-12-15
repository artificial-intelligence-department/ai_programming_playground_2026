#include <iostream>
#include <cstdio>
using namespace std;

int main(){
    int n, m;
    scanf("%d %d" n, m);
    char** matrix = new *char[n];
    for(int i = 0; i < n;i++){
        matrix[i] = new char[m];
    }
    int count = 0;
    int cur = 0;
    int best = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%c", matrix[i][j]);
            if(matrix[i][j] == '.'){
                count++;
                if(matrix[i][j-1]){
                    cur++;
                }
                else if{
                    cur = 0;
                }
                if(cur>best){
                    best = cur;
                }
            }
        }
    }
    printf("%d %d\n" count, best);
    // Порахувати загальну кілкість символів n*m, потім порахувати скільки Х, поділити Х на загальну кілкість символів * 100, вивести
    // потім в циклі де шукаємо найбільшу довжину вільних місць створити start, newstart, коли починаємо новий cur, start = i + 1;
    return 0;
}