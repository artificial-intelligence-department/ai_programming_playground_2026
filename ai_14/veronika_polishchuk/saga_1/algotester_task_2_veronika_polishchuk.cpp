#include <iostream>

using namespace std;

const int MAX = 1000000000;
int main(){
   int n, x, mn = MAX, k = 0, i = 0;

   cin >> n;
   // Вимога 8: цикл do while.
   // Умова гарантує n >= 1, тож тіло циклу виконається хоча б раз.
   do {
       cin >> x;

       if (x <= mn){
           k++;
           mn = x;
       }
       i++;
   } while (i < n);

   cout << k;
   return 0;
}
