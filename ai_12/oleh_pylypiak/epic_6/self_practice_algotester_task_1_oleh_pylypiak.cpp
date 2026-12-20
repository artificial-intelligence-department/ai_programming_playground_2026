//0682
//Без шісток
#include <iostream>
using namespace std;

struct Number {
    int digits[20];
    int len;

    void parse(long long n) {
        len = 0;
        if (n == 0) {
            digits[len++] = 0;
            return;
        }
        while (n > 0) {
            digits[len++] = n % 10;
            n /= 10;
        }
    }
    long long countValid() {
        long long ans = 0;
        bool hasSix = false;
        long long pow9[20];
        pow9[0] = 1;
        for (int i = 1; i < len; i++) {
            pow9[i] = pow9[i - 1] * 9;
        }
        for (int i = len - 1; i >= 0; i--) {
            int d = digits[i];
            int smaller = (d > 6) ? (d - 1) : d;
            ans += smaller * pow9[i];
            if (d == 6) {
                hasSix = true;
                break;
            }
        }
        if (!hasSix) {
            ans++;
        }
        return ans;
    }
};
int main() {
    long long a, b;
    if (!(cin >> a >> b)) return 0;

    Number nb, na;
    nb.parse(b);
    na.parse(a - 1);

    cout << nb.countValid() - na.countValid() << "\n";
    return 0;
}