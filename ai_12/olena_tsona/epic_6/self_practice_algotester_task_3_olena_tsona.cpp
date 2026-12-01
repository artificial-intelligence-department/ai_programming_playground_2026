#include <cstdio>

int main() {
    double m;
    double n;
    double ans;
    
    scanf("%lf %lf", &m, &n);
    
    ans = (m + 1) / (m - n + 1);   
    
    printf("%.8f\n", ans);
    
    return 0;
}
