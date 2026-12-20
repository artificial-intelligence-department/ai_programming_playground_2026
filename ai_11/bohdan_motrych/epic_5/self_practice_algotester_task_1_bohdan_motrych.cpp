#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;

    while (n--) {
        string s;
        cin >> s;

        int pos = 1;

        while (pos < s.length() && !isupper((unsigned char)s[pos])) {
            pos++;
        }

        cout << s.substr(pos) << s.substr(0, pos) << '\n';
    }

    return 0;
}
