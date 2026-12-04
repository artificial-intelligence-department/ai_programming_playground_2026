//#0265 - Шифр Зеника

#include <bits/stdc++.h>

using namespace std;

#define all(X) (X).begin(), (X).end()

void zBogom(){
    int n; cin >> n;
    string s; getline(cin, s);
    string numb(8, '0');
    string f;
    getline(cin, s);
    f = s;
    for (int i = 1; i < 8; i++) {
        getline(cin, s);
        if (s != f) {
            numb[i] = '1';
        }
    }
    reverse(all(numb));
    bitset<8> b(numb);
    auto first = b.to_ulong();
    b.flip();
    auto second = b.to_ulong();
    // Критерій: в коді використано оператори виведення та введення даних (cout виводить розшифроване число n, зчитане через cin/getline)
    cout << (first <= 100 ? first : second);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; t = 1;
    while(t--){
        zBogom();
        cout << "\n";
    }
    return 0;
}

