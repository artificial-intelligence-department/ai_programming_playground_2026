#include <iostream>
using namespace std;
int main() {
    int c;
    cin >> hex >> c;
    int a = (c >> 8)&255;
    int b = (c >> 1);
    if (c < 0 || c > 65535)
    {
        return 0;
    }
    cout << hex << a << endl;
    cout << hex << b << endl;
    int k = a ^ b;
    int mask = (1 << k);
    if (mask == 0)
    {
        cout << "EVEN";
    }
    else
    {
        cout << "ODD";
    }
    return 0;
}