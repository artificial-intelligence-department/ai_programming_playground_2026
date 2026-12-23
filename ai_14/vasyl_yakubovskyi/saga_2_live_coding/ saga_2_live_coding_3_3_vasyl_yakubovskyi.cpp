#include <cstdio>

using namespace std;

void FindSmBig(int *a, int n, int *&Sm, int *&Big){
    Sm = a;
    Big = a;
    for(int *p = a; p < a + n; p++){
        if(*p < *Sm){
            Sm = p;
        }
        if(*p >= *Big){
            Big = p;
        }
    }
}

int main (){
    int n = 0;

    if(scanf("%d", &n) != 1 || n < 1 || n > 1000){
        printf("Error!\n");
        return 1;
    }

    int *a = new int[n];

    for(int *p = a; p < a + n; p++){
        if(scanf("%d", p) != 1 || *p < 1 || *p > 1000){
            printf("Error!\n");
            return 1;
        }
    }

    int *Sm;    
    int *Big;
    int count = 0;


    FindSmBig(a, n, Sm, Big);

    for(int *p = a; p < a + n; p++){
        if(*p == *Sm){
            count++;
        }
    }
    if(count == 0) count = 1;
    printf("%d %d\n", *Sm, static_cast<int>(Sm - a + 1));
    printf("%d %d\n", *Big, static_cast<int>(Big - a + 1));
    printf("%d\n", count);

    int *left = Sm;
    int *right = Big;

    if(left > right){
        int *tmpP = left;
        left = right;
        right = tmpP;
    }   
    
    while(left < right){
        int tmp = *left;
        *left = *right;
        *right = tmp;
        right--;
        left++;
    }

     for(int *p = a; p < a + n; p++){
        if(p != a){
            printf(" ");
        }
        printf("%d",*p);
    }
    printf("\n");
    

    delete [] a;

    return 0;
}