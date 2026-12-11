/*
Задача Algotester: Верховна Рада
Зубак Тетяна
ШІ-12
*/
#include <cstdio>

using namespace std;

long long nsd(long long a, long long b){
    return b == 0 ? a : nsd(b, a % b);
}

int main(){
    int n;
    scanf("%d", &n);
    long long g = 0, sum = 0, a;
    for(int i = 0; i < n; i++) {
        scanf("%lld", &a);
        g = nsd(g, a);
        sum += a;
    }
    printf("%lld\n", sum / g);
    return 0;
}