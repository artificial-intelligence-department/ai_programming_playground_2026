#include <cstdio>

using namespace std;

void find_weights(int * list, int len, int* &maxind, int* &minind){
    for (int i = 0; i < len; ++i){
        if(*(list+i) >= *maxind){
            maxind = list+i;
        }
        if(*(list+i) < *minind){
            minind = list+i;
        }
    }
}


int main(){
    int n;
    while(scanf("%d", &n) != 1 || n < 1 || n > 1000){
        int c;
        while ((c=getchar()) != '\n' && c != EOF) {}
        printf("Введіть n  >= 1 та <= 1000\n");
    }
    int * l = new int[n];
    for ( int i = 0; i < n; ++ i){
        while(scanf("%d", &l[i]) != 1 || l[i] < 1 || l[i] > 1000){
            int c;
            while ((c=getchar()) != '\n' && c != EOF) {}
            printf("Введіть вагу >= 1 та <= 1000\n");
        }
    }
    int* max = l;
    int* min = l;
    find_weights(l, n, max, min);
    printf("%d %d\n", *min, (int)(min-l)+1);
    printf("%d %d\n", *max, (int)(max-l)+1);

    int counter = 0;
    for ( int i = 0; i < n; i++){
        if (*(l+i) == *min) counter++;
    }
    printf("%d\n", counter);
    bool flag = false;
    if ((int)(min-l) < (int)(max-l)){
        flag = true;
    }
    if(n == 1) {printf("%d", *l);
        return 0;
    }
    for ( int i =0; i < n; i++){
        if (flag && l+i == min){
            printf("%d ", *max);
        }
        if(flag && l+i == max)continue;
        if(!flag && l+i == min)continue;        
        if (!flag && l+i == max){
            printf("%d ", *min);
        }
        printf("%d ", *(l+i));
    }
    delete[] l;
    return 0;
}