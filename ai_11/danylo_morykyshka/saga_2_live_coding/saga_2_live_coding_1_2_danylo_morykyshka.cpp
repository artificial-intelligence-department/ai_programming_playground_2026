#include <iostream>

using namespace std;

int fibbonachI(int a, int b, int n)
{
    if(n == 0){
        return 0;
    }
    return a + b + fibbonachI(a + b, b, n - 1);
}


int main()
{
    int a, b, M, n;
    cin >> a >> b >> M >> n;
    int sum = fibbonachI(a, b, n);
    if(sum > M){
        sum = M;
    }
    cout << sum;
}