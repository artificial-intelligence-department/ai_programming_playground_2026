#include <cstdio>

int main(){
    int n = 0, L = 0;
    if(scanf("%d %d", &n, &L) != 2)return 0;
    if(n < 1 || n > 2000 || L < 1 || L > 1000000)return 0;
    int arr[2000];
    for(int i = 0; i<n; i++){
        if(scanf("%d", &arr[i]) != 1 || arr[i] < 1 || arr[i] > 10000)return 0;
    }
    int maxCount = 0, pos = 0, totalLen = 0;
    for(int i = 0; i<n; i++){
        int sum = arr[i], count = 1;
        if((sum <= L) && (count > maxCount)){
                maxCount = count;
                pos = i+1;
                totalLen = sum;
        }
        for(int j = i+1; j<n; j++){
            sum += arr[j];
            count++;
            if((sum <= L) && (count > maxCount)){
                maxCount = count;
                pos = i+1;
                totalLen = sum;
            }
        }
    }
    printf("%d %d\n%d\n", maxCount, pos, totalLen);
    return 0;
}