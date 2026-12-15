#include <iostream>
using namespace std;

int main(){
    int n,B;
    if(scanf("%d %d",&n,&B) != 2){
        printf("ERROR");
        return 0;
    }
    int arr[2005];
    for (int i = 0; i < n; i++)
    {
        if(scanf("%d", &arr[i]) != 1){
            printf("ERROR\n");
            return 0;
        }
    }
    int count_variants = 0;
    for (int i = 0; i < n - 1; i++)
    {
        int first_digit = arr[i];
        for (int j = 0; j < n - i - 1; j++)
        {
            if(j+1 < n-1){
                int second_digit = arr[j+1];
                if(first_digit + second_digit == B){
                        count_variants++;
                    }
                }
            }
    }
    if(count_variants == 0){
        printf("NO");
        return 0;
    }
    else{
        printf("%d\n",B);
        printf("%d",count_variants +1 );
    }
    
}