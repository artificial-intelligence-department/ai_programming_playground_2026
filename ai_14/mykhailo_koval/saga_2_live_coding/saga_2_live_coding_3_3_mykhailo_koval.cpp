#include <stdio.h>

using namespace std;

void findIndex(int *w, int n, int &minIndx, int &maxIndx){
    int minw = (*w);
    minIndx = 0;
    int maxw = (*w);
    maxIndx = 0;
    for(int i = 1; i < n; i++){
        bool indx = false;
        if((*(w + i)) < minw){
            minw = (*(w + i));
            indx = true;
        }
        if(indx){
            minIndx = i;
        }
    }
    for(int i = n - 1; i >= 0; i--){
        bool indx = false;
        if((*(w + i)) > maxw){
            maxw = (*(w + i));
            indx = true;
        }
        if(indx){
            maxIndx = i;
        }
    }
}



int main(){
    int n;
    while(true){
        printf("Ведіть кількість кошиків: ");
        if(scanf("%d", &n) == 1 && n >= 1 && n <= 1000){
            break;
        }
        while(getchar() != '\n');
    }
    bool isValid = false;
    int *w = new int[n];
    while(true){
        while(getchar() != '\n');
        for(int i = 0; i < n; i++){
            if(scanf("%d", &(*(w + i))) != 1 || (*(w + i)) < 1 || (*(w + i)) > 1000){
                printf("Невалідне значення, введіть ваги наново: ");
                break;
            }
            if(i == (n - 1)){
                isValid = true;
            }
        }
        if(isValid){
            break;;
        }
    }
    
    int minIndex, maxIndex;
    findIndex(w, n, minIndex, maxIndex);

    printf("%d %d\n", (*(w + minIndex)), minIndex + 1);
    printf("%d %d\n", (*(w + maxIndex)), maxIndex + 1);

    int count = 0;
    int minw = (*(w + minIndex));
    for(int i = 0; i < n; i++){
        if((*(w + i)) == minw){
            count++;
        }
    }
    printf("%d\n", count);

    int right, left;
    if(maxIndex > minIndex){
        right = maxIndex;
        left = minIndex;
    } else {
        right = minIndex;
        left = maxIndex;
    }
    while(right >= left){
        int temp = (*(w + right));
        (*(w + right)) = (*(w + left));
        (*(w + left)) = temp;
        right--;
        left++;
    }
    for(int i = 0; i < n; i++){
        printf("%d ", (*(w + i)));
    }
    printf("\n");

    delete[] w;
    return 0;
}