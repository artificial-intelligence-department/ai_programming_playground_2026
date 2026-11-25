/*  
Algotester 5
Варіант 2 
Ярошенко Володимир 
11 група 
*/
#include <iostream>
using namespace std;
void cave(char** a, int n, int m) {
for(int i=0; i<m; i++) {
    for(int j= n-1; j>=0; j--) {
        if(j != n-1 && a[j][i] == 'S') {
            if (a[j+1][i] == 'O') {
                char temp = a[j][i];
                a[j][i] = 'O';
                a[j+1][i] = temp;
                j+=2;
            }
            else {
                continue;
            }
        }
        else {
            continue;
        }
    }
}
}

int main() {
int n = 0, m =0;
cin >> n >> m;
char** a = new char*[n];
for(int i = 0; i<n; i++) {
    a[i] = new char[m];
}
for(int i =0; i<n; i++) {
    for(int j = 0; j<m; j++) {
    cin >> a[i][j];
}
}
cave(a, n, m);
for(int i =0; i<n; i++) {
    for(int j=0; j<m; j++) {
        cout << a[i][j];
    }
    cout << endl;
}

for(int i =0; i<n; i++) {
    delete[] a[i];
}
delete[] a;
a = nullptr;
    return 0;
}