#include <iostream>
using namespace std;

int main() {
int n =0 ,m=0;
cin >> n >> m;
int min =10001, max =0;
// [Вимога 7] Двовимірний масив n x m: матриця, у якій шукаємо максимуми стовпців
int** a = new int*[n];
for(int i = 0; i<n; i++) {
    a[i] = new int[m];
}
for(int i =0; i<n; i++) {
    for(int j =0; j<m; j++) {
        cin >> a[i][j];
    }
}

for(int j =0; j<m; j++) {
    int maxij = 0;
    for(int i =0; i<n; i++) {
        if(a[i][j] > maxij) {
            maxij = a[i][j];
        }
    }
    if(maxij < min) {
        min = maxij;
    }
}
cout << min;
for(int i = 0; i < n; i++) {
        delete[] a[i];
    }
    delete[] a;
return 0;
}