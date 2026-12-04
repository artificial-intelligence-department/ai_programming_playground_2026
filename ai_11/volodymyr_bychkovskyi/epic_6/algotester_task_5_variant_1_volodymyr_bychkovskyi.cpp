/*
Назва: Алготестер 5
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;
    cin >> a >> n;

    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;
        r--;
        c--;

        for (int j = 0; j < 8; j++) {
            a ^= ((unsigned long long)1 << (r * 8 + j));
            a ^= ((unsigned long long)1 << (j * 8 + c));
        }
        a ^= ((unsigned long long)1 << (r * 8 + c));
    }

    cout << a << '\n';
    return 0;
}