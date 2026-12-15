#include <cstdio>
using namespace std;
#include <string>

int main () {
    int n, m;
    scanf("%d %d", &n, &m);
    string names[m];
    for (int i = 0; i<m; i++){
        scanf("%s", &names[i]);
    }
    int** table=new int(n);
    for (int i = 0; i<m; i++){
        int *table[n]=new int(m); 
    }
    for (int i = 0; i<m; i++){
        for (int j = 0; j<n; j++){
            scanf("%d", &table[m][n]);
        }
    }
    int sum[m]={0};
    for (int i = 0; i<m; i++){
        for (int j = 0; j<n; j++){
            sum[m]+=table[m][n];
        }
    }

    int max=0;
    int sum1=0;
    for (int i = 0; i<m; i++){
        sum1+=sum[m];
        printf("%d", &sum[m]);
        if (sum[i]>sum[max]){
            max = i;
        }
    }
    printf("%s", &names[max]);
    printf("%d", &sum);

    int min=m;
    for (int i = m; i>0; i--){
        if (sum[i]<sum[min]){
            min = i;
        }
    }
    printf("%s", &names[min]);
}