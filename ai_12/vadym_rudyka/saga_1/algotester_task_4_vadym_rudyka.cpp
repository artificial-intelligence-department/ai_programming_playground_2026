// Коля, Вася і двері
#include <iostream>
#include <string>

using namespace std;

// двовимірний масив, dp[a][b] це найдовший паліндром в підрядку від a до b (критерій 7)
int dp[1011][1011];

int main(){
    string s;
    cin >> s;
    int m = s.length();

    for (int i = 0; i < m; i++){
        dp[i][i] = 1;
    }

    // for цикл, заповнюємо таблицю dp для все довших підрядків (критерій 10)
    for (int len = 2; len <= m; len++){
        for (int a = 0; a + len - 1 < m; a++){
            int b = a + len - 1;
            if (s[a] == s[b]){
                dp[a][b] = dp[a + 1][b - 1] + 2;
            } else {
                dp[a][b] = dp[a + 1][b];
                if (dp[a][b - 1] > dp[a][b]){
                    dp[a][b] = dp[a][b - 1];
                }
            }
        }
    }

    int n;
    cin >> n;

    // do while, запити обробляються мінімум один раз (критерій 8)
    do {
        int a, b;
        cin >> a >> b;
        cout << (b - a + 1) - dp[a - 1][b - 1] << " ";
        n--;
    } while (n > 0);

    return 0;
}