#include <iostream>
using namespace std;

int main() {

    int m, f;
    do {
    cin >> m >> f;
    } while (m < 0 || f < 0 || f > 15);

    int type1 = 1;
    int type2 = 2;
    int type3 = 4;
    int type4 = 8;

    for (int i = 3; i >= 0; i--) {
        cout << ((m >> i) & 1);
    }

    cout << endl;

    int needed = 0;
    int count = 0;

    if (f == 1 || f == 2 || f == 4 || f == 8) count = 1;
    else if (f == 3 || f == 5 || f == 9 || f == 6 || f == 10 || f == 12) count = 2;
    else if (f == 7 || f == 11 || f == 13 || f == 14) count = 3;
    else if (f == 15) count = 4;

   cout << count << endl;

   if (f <= m) cout << "YES" << endl;
   else cout << "NO" << endl;

   int no = 0;

   if (f > m) {
    no = f - m;

    for (int i = 3; i >= 0; i--) {
        cout << ((no >> i) & 1);
    }

   }


    return 0;
}