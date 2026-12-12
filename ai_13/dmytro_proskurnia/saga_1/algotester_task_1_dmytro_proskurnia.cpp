//#2442 - Ігор та дартс

#include <bits/stdc++.h>

using namespace std;

void zBogom(){
    // Критерій: в коді використана як мінімум одна цілочисельна змінна (n зберігає розмір поля, ans накопичує суму балів)
    int n; cin >> n;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char x; cin >> x;
            if (x == '.') continue;
            ans += min({i, j, n-i-1, n-j-1}) + 1;
        }
    }
    cout << ans;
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

