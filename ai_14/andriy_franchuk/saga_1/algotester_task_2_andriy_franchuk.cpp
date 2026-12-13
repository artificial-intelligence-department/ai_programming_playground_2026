#include <iostream>
#include <cmath>

using namespace std;

bool isConnected(long long x1, long long y1, long long r1, long long x2, long long y2, long long r2) {
    long long dx = x1 - x2;
    long long dy = y1 - y2;
    long long r_sum = r1 + r2;
    return (dx * dx + dy * dy <= r_sum * r_sum);
}

// Критерій 12: в коді використано рекурсивну функцію - шукає групи кіл
void dfs(int v, int n, long long S[][3], bool visited[]) {
    visited[v] = 1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && isConnected(S[v][0], S[v][1], S[v][2], S[i][0], S[i][1], S[i][2])) {
            dfs(i, n, S, visited);
        }
    }
}

int main() {
    // Критерій 7: в коді використаний двовимірний масив - зберігає координати і радіуси кіл
    long long S[1000][3];
    bool visited[1000];
    int N;
    cin >> N;

    for(int i = 0; i < N; i++){
        cin >> S[i][0];
        cin >> S[i][1];
        cin >> S[i][2];
        visited[i] = 0;
    }

    int count = 0;
    for (int i = 0; i < N; i++) {
        if (visited[i]) {
            // Критерій 11: в коді використано оператори break і continue - break виходить з циклу, continue переходить до наступного введення
            continue;
        }
        count++;       
        dfs(i, N, S, visited);
    }

    cout << count << endl;
    return 0;
}