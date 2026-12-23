#include <cstdio>
using namespace std;

void findMax(int** a, int n, int m, int &bestRow, int &bestCol){
    int i,j,best= -1;
    for(i=0; i<n; i++){
        for(j=0; j<m; j++){
            if(a[i][j]>best){
                best=a[i][j];
                bestRow=i+1;
                bestCol=j+1;

            }
        }
    }

}

int main(){
    int n,m,i,j,sum, empty=0, common=0, bestRow=0, bestCol=0, full;
    do{scanf("%d %d", &n, &m);} while(n<1 || n>100|| m<1 || m>100);

    int ** a= new int* [n];
    for(i=0; i<n;i++){
        a[i]= new int [m];
        for(j=0; j<m; j++){
            do{scanf("%d", &a[i][j]);} while(  a[i][j]<0 || a[i][j]>1000);
        }
    }
    for(i=0; i<n;i++){
        sum=0;
        for(j=0; j<m;j++){
            sum+=a[i][j];
            if(a[i][j]==0){empty++;}
        }
        printf("%d", sum);
        if(i<n-1){printf(" ");}
    }

    printf("\n%d\n", empty);
    findMax(a, n ,m, bestRow, bestCol);
    printf("%d %d\n", bestRow, bestCol);

    for(j=0; j<m; j++){
        full=1;
        for(i=0; i<n; i++){
            if(a[i][j]==0){full=0;}
            
        }
        common+= full;

    }

    printf("%d\n", common);

    for(i=0; i<n; i++){
        delete[] a[i];
    }
    delete[] a;

    return 0;
}