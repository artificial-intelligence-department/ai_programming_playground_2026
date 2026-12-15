#include <iostream>

using namespace std;

void ToSixteen (int n, int &m ) {
    for (int i = 0; i < 5; i++){
    m = n / 16;
    }
    return ToSixteen(n, m);
    
} 

int main() {
    int m;
    int n;
    cin >> n;

    ToSixteen (n , m);
    cout << m << endl;
    return 0;
}