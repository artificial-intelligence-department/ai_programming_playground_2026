#include <iostream>
#include <cstring>

using namespace std;

int stepin (int s) {
    int t = 1;
    int p = 1;
    while (t != s) {
        p *= 16;
        t ++;
    }
    return p;
}

int main() {
    
    char art[8];
    for (int i = 0; i < 8; i++) {
        cin >> art[i];
        if (art[i] < 0 && art[i] > 9 && art[i] > 'Z' && art[i] < 'A') {
            cout << "Wrong input!";
            return 1;
        }
    }
    int pol = 0;
    for (int i = 0; i < 2; i++) {
        int st = stepin(i);
        if (art[i] >= 'A' && art[i] <= 'Z') {
            pol += (art[i] + 10 - 'A');
        } else {
            pol += (art[i] - '0');
        }
    }
    cout << pol << " ";
    int prym = 0;
    for (int i = 2; i < 4; i++) {
        int st = stepin(i);
        if (art[i] >= 'A' && art[i] <= 'Z') {
            prym += (art[i] + 10 - 'A');
        } else {
            prym += (art[i] - '0');
        }
    }
    cout << prym << endl;
long long pr = 0;
for (int i = 4; i <= 7; i++) {
    int st = stepin(i);
        if (art[i] >= 'A' && art[i] <= 'Z') {
            pr += (art[i] + 10 - 'A');
        } else {
            pr += (art[i] - '0');
        }
    }
int hrn = pr % 100;
int kop = pr / 100;
cout << hrn << ".";
if (kop < 10) {
     cout << 0 << kop << endl;
} else {
    cout << kop << endl;
}
pr = pr * 100 * prym;
int fhrn = pr / 100;
int fkop = pr %100;
cout << fhrn << ".";
if (fkop < 10) {
     cout << 0 << fkop << endl;
} else {
    cout << fkop << endl;
}
int cat;
if (hrn < 100) {
    cat = 1;
}
if (hrn >= 100 && hrn <=299) {
    cat = 2;
}
if (hrn >= 300 && hrn <=599) {
    cat = 3;
}
if (hrn >= 600) {
    cat = 4;
}
switch (cat) {
    case 1: cout << "CHEAP"; break;
    case 2: cout << "MEDIUM"; break;
    case 3: cout << "PREMIUM"; break;
    case 4: cout << "LUXURY"; break;
    default: cout << "WRONG"; break;
}

}