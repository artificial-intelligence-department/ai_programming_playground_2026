#include <cstdio>

using namespace std;

int main(){
    int p[2001];
    int n, B;
    scanf("%d %d", &n, &B);

    for (int i = 0; i<n; i++){
        scanf("%d", &p[i]);
    }

    int sum = 0;
    int maxsum = 0;
    int count = 0;
    int maxcount = 0;

    for (int i = 0; i<n-1; i++){
        for (int j = i+1; j<n; j++){
            if (p[i] + p[j] > maxsum && p[i]+p[j] <= B){
                count = 0;
            }
            if (p[i]+p[j]>=maxsum && p[i]+p[j] <= B){
                count++;
                maxsum = (p[i] + p[j]);
            }
            if (count >= maxcount){
                maxcount = count;
            }
            
        }
    }
    if (count == 0){
        printf("NO");
    }
    else{
        printf("%d\n%d", maxsum, maxcount);
    }
    return 0;
}