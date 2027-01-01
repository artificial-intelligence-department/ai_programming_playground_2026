#include <iostream>


int main(){
    int n;
    scanf("%d",&n);
    int *arr = new int[n]();
    for (int *p = arr; p < arr + n; p++)
    {
        scanf("%d", p);
    }
    
    int min_index = 0;
    int max_index = 0;
    for (int* p = arr; p < arr + n; p++)
    {
        min_index = *p;
        max_index = *p;
        if(p < p+1){
            min_index = *p;
        }
        if(p >= p+1){
            max_index = *p;
        }
    }
    printf("%d %d" , min_index , max_index);
    
    return 0;
}