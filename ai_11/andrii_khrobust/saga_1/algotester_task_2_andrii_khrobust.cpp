//Красива матриця №2696
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    static int a[1000][1000]; //критерій №7 двовимірний масив для заповнення матриці іпроходження нею
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }
    int count = 0;
    int expected = 1;
    for (int row = n - 1; row >= 0; row--) {
        int i = row;
        int j = 0;
        while (i < n && j < n) {
            if (a[i][j] != expected) {
                count++;
            }
            expected++;
            i++;
            j++;
        }
    }
    for (int col = 1; col < n; col++) {
        int i = 0;
        int j = col;
        while (i < n && j < n) {
            if (a[i][j] != expected) {
                count++;
            }
            expected++;
            i++;
            j++;
        }
    }
    cout << count << '\n';
    return 0;
}