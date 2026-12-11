#include <iostream>
#include <string>
using namespace std;

string a, b;
int n, m;

bool S(int j) {
    if (j < 0 || j > n - m) return false;
    for (int i = 0; i < m; i++)
        if (a[j + i] != b[i]) return false;
    return true;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        cin >> a >> b;
        n = a.length();
        m = b.length();
        int d = n - m;   

        bool sergei;
        if (d % 2 == 1) {
            sergei = S((d - 1) / 2) && S((d + 1) / 2);
        } else {
            int k = d / 2;
            sergei = S(k) || (S(k - 1) && S(k + 1));
        }

        cout << (sergei ? "Sergei" : "Larry") << "\n";
    }
    return 0;
}