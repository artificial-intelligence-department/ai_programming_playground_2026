#include <iostream>

using namespace std;

int main(){
    int n, b;
    cin >> n >> b;
    int power =1, changed=0;
    while (n > 0) {
        int res = n % b;
        changed += res*power;
        power *= 10;
        n /= b;
    }
    cout << changed;

    
    return 0;
}