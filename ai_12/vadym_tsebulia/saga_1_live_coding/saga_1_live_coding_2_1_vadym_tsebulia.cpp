#include <iostream>
using namespace std;

int main(){
        int c;
        if (!(cin >> c)) return 0;
        if (cin < 0 || cin > 65535) return 0;

        cout << (c >> 16) & 0xFF << endl;
        
}