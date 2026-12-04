
/*
    Задача: Алготестер 5 лаба варіант 1
    Автор: Лисенко Катерина
    Група: ШІ-12
*/
#include <iostream>
using namespace std;

int main () {
    unsigned long long a;
    int n;

    cin >> a >> n;

   for( int i = 0; i < n; i++ ) {
    int R, C;
    cin >> R >> C;
    R--, C--;
    for ( int cols = 0; cols < 8; cols++) {
        int pos = R*8 + cols;
        a ^= (1ULL << pos);
    }
       for ( int rows=0; rows < 8; rows++ ) {
        if (rows == R) continue;
         int pos = rows * 8 + C;
         a ^= (1ULL << pos);
          }
   }
cout << a;
}