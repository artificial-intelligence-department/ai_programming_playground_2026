#include <iostream>
using namespace std;

int main() {
    int n;
    int p[5005];
    if (!(cin >> n) || n < 0 || n > 5000) {
        cin.clear();
        cin.ignore(1000, '\n');
    } 
    for (int i = 0; i < 5000; i++) {
        cin >> p[i];
    }
    return 0;

}