#include <iostream>
using namespace std;
//використання двовимірного масиву
char a[1005][1005];

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    for (int j = 0; j < m; j++) {
        int k = 0;                      
        for (int i = 0; i < n; i++)
            if (a[i][j] == '*') k++;

        for (int i = 0; i < n; i++) {
            if (i >= n - k) a[i][j] = '*';
            else a[i][j] = '.';
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cout << a[i][j];
        cout << "\n";
    }
    return 0;
}