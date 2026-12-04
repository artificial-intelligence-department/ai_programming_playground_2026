/*  
self practice 
Дохнюк Богдан 
ШІ-14
задача : Лотерея 
*/
#include <iostream>
using namespace std;

int a[1001][1001];

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    int ans = 1000000;

    for (int j = 0; j < m; j++) {
        int mx = 0;
        for (int i = 0; i < n; i++)
            if (a[i][j] > mx)
                mx = a[i][j];
        if (mx < ans)
            ans = mx;
    }

    cout << ans;
    return 0;
}
