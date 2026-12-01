#include <iostream>

using namespace std;

int main(){
    int n;
    cin>>n;
    
    int zeros = 0;
    // Критерій 8: в коді використаний do while цикл 
    do {
        n /= 5;
        zeros+=n;
    } while (n >0);
    
    cout << zeros << endl;
}