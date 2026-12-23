#include <iostream>
#include <cstdio>
#include <string>

using namespace std;

int main() {
    int w, p;

    cin >> w;
    if (cin.fail() || w < 1 || w > 65535) {
        return 0;
    }

    cin >> p;
    if (cin.fail() || p < 1 || p > 65535) {
        return 0;
    }

    printf("%04X ", w);
    printf("%04X ", p);

    int cost = (w * p) / 1000;

    printf("%06X\n", cost);

    bool ok = w > 19999;

    string type;
    switch (ok) {
        case false:
            type = "BAG";
            break;
        case true:
            if (w <= 39999) {
                type = "BOX";
            } else {
                type = "CREATE";
            }
            break;

    }

   
    
    int sum = 0;
    while (w != 0) {
        int n = w % 16;
        sum += n;
        w = w / 16;
    }
    while (p != 0) {
        int n = p % 16;
        sum += n;
        p = p / 16;
    }
    while (cost != 0) {
        int n = cost % 16;
        sum += n;
        cost = cost / 16;
    }
    

    int irl = sum / 16;
    irl = irl * 16;
    sum = sum - irl;

    string irluk = "123456789ABCDEF";
    cout << irluk[sum - 1] << endl;

    cout << type << endl;
    return 0;
}