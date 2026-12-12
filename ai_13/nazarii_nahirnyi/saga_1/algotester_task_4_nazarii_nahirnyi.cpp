#include <iostream>
using namespace std;

char s[100005];
char pattern[7] = "TOILET";

int matchAt(char* p) {
    for (int i = 0; i < 6; i++) {
        if (p[i] != pattern[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int k;
    cin >> k;
    cin >> s;
    int count = 0;
    char* p = s;
    while (*p != '\0') {
        if (matchAt(p) == 1) {
            count++;
            if (count >= k) {
                break;
            }
            p += 6;
            continue;
        }
        p++;
    }
    if (count >= k) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
