#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int x[100005];
    
    for(int i = 0; i < n; i++) {
        cin >> x[i];
    }
    int p;
    cin >> p;
    
    int count = 0;
    
    int left = p;
    int right = p;
    
    for (int i = 0; i < n; i++ ) {
        
        if ( x[i] > right || x[i] + 1 < left ) continue;
        if (x[i] < left) left = x[i];
        if (x[i] + 1 > right) right = x[i] + 1;
        
        count ++;
        
    }
    cout << count;
}