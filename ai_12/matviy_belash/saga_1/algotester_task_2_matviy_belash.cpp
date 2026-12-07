#include <iostream>
using namespace std;

int main(){

    const long long MOD = 1000000007;
    int n;
    cin >> n;

 
    long long a[2001] = {0};   // Критерій 6: одновимірний масив - значення a[i] для кожного i до n 
    a[1] = 1;
    a[2] = 0;
    a[3] = 0;
    a[4] = 2;

    for(int i = 5; i <= n; i++){
        long long r = (i + 1) * a[i - 1] - (i - 2) * a[i - 2] - (i - 5) * a[i - 3] + (i - 3) * a[i - 4];
        r %= MOD;
        if(r < 0) r += MOD;
        a[i] = r;
    }

    cout << a[n] << endl;
    return 0;
}