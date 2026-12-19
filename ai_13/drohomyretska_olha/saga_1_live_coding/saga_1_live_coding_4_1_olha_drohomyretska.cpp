#include <iostream>
using namespace std;
int main () {
    int n, b;
    cin >> n >> b;
    if (n < 0 || n > 1000000 || b < 2 || b > 16) {
        cout << "Помилка" << endl;
        return 0;
    }
if (b == 2){
    cout << (n / 8) % 2;
    cout << (n / 4) % 2;
    cout << (n / 2) % 2;
    cout << n % 2 << endl;
}
if (b == 16) {
    cout << dec << endl;
}
if (b == 8) {
    cout << (n / 8) % 8;
    cout << (n / 4) % 8;
    cout << (n / 2) % 8;
    cout << n % 8 << endl;
}

cout << b << endl;
  return 0;  
}