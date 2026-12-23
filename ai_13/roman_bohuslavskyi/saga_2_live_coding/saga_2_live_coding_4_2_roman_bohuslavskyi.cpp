#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

int main() {
    int n, p;
    cin >> n >> p;

    int adresa[1001];
    int used[1001]{};
    int length[1001];
    int final[1001];

    for (int i = 0; i < n; i++) {
        cin >> adresa[i];
    }

    int finalc = 0;
    int standing = p;
    for (int i = 0; i < n; i++)
{    for (int i = 0; i < n; i++) {
        if (used[i] == 1) continue;
        for (int j = 0; j < n; j++) {
            if (used[j] == 1) continue;
            int l;
            if (standing > adresa[j]) l = standing-adresa[j];
            else l = adresa[j]-standing;
            length[j] = l;
        }
        int min = 0;
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (used[i] == 1) continue;
            if (used[min] == 1) {
                min++;
                count++;
                continue;
            }
            if (length[min] > length[i]) min = i;
            count = 0;
        }

        if (count != 0) min--;
        standing = adresa[min];
        final[finalc] = min;
        finalc++;
        used[min] = 1; 
    }}
    for (int i = 0; i < n; i++) {
        cout << final[i]+1 << " ";
    }
}