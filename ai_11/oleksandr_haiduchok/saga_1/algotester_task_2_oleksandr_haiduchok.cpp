#include <iostream>
#include <cstdio>
using namespace std;
int main(){
    int n = 0;
    int m = 0;
    cin >> n >> m;
    double arr[n];
    int max = 0;
    for(int i = 0; i < n; i++){
        cin >> arr[i];
        if(arr[i] > max){
            max = arr[i];
        }
    }
    double left = 0;
    double right = max;
    int f = 0;
    while(f!=100){
        double mid = (right + left)/2;
        long long len = 0;
        if(mid > 0){
            for(int g = 0; g < n; g++){
                len += (long long)(arr[g]/mid);
            }
        }
        if(len >= m){
            left = mid;
        }
        else{
            right = mid;
        }
        f++;
    }
    printf("%.7f", left);
    return 0;
}