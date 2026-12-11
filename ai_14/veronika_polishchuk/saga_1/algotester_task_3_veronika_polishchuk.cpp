#include <iostream>

using namespace std;

int main(){
   int n, k, c, ans;

   cin >> n >> k >> c;

   int need = 4 * n;

   for (int i = 1; i <= need; i++) {
       // Вимога 11: оператор continue.
       // Якщо підков у i ящиках недостатньо, переходимо до наступної ітерації.
       if (i * k < need) continue;

       // Вимога 11: оператор break.
       // Завершує цикл після знаходження мінімальної достатньої кількості ящиків.
       ans = i * c;
       break;
   }

   cout << ans << endl;
   return 0;
}
