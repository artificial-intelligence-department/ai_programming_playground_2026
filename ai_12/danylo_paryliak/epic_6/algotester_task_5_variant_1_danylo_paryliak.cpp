#include <iostream>

using namespace std;

int main(){

    unsigned long long a;
    int n;

    cin >> a >> n;

    for(int i = 0 ;i < n;i++){
        int r,c;
        cin >> r >> c;
        r--;
        c--;

        unsigned long long mask = 0;
        for(int j = 0 ;j < 8;j++){
            mask |= (1ull << (r * 8 + j));
            mask |= (1ull << (j * 8 + c));
        }
        a ^= mask;
    }
    cout << a <<"\n";
    return 0;
}