#include <iostream>

using namespace std;
// Вимога 17: вказівники.
// Параметри x і y це вказівники, тобто адреси змінних у пам'яті.
// Потрібні, щоб функція змінила самі a, b, c у main, а не їхні копії.
void order(int *x, int *y){
   if (*x > *y){
       int t = *x;
       *x = *y;
       *y = t;
   }
}

int main(){
   int a, b, c;

   cin >> a >> b >> c;

   order(&a, &b);
   order(&b, &c);
   order(&a, &b);

   if (a + b <= 47) cout << "YES";
   else cout << "NO";
   return 0;
}
