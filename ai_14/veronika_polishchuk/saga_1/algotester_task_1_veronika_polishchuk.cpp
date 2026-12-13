#include <iostream>
using namespace std;


const int N = 100000;


// Вимога 16: власна структура даних.
// Для вершини зберігає три числа, які не змінюються при повороті й зсуві мапи:
// len = квадрат довжини сторони, dot і cross = скалярний та векторний добуток цієї сторони з наступною.
struct Feature {
   long long len, dot, cross;
};


bool same(Feature x, Feature y) {
   return x.len == y.len && x.dot == y.dot && x.cross == y.cross;
}


void build(long long p[][2], int n, Feature f[]) {
   // Вимога 10: цикл for, проходить по всіх вершинах.
   for (int i = 0; i < n; i++) {
       int j = (i + 1) % n;
       int k = (i + 2) % n;


       long long ax = p[j][0] - p[i][0];
       long long ay = p[j][1] - p[i][1];
       long long bx = p[k][0] - p[j][0];
       long long by = p[k][1] - p[j][1];


       f[i].len = ax * ax + ay * ay;
       f[i].dot = ax * bx + ay * by;
       f[i].cross = ax * by - ay * bx;
   }
}


// Вимога 7: двовимірні масиви. a[i][0] = x, a[i][1] = y.
// a — точки на мапі Зеника, b — точки на мапі з контрольної точки.
long long a[N][2], b[N][2];
Feature fa[N], fb[N];


// Вимога 6: одновимірний масив.
// pref[i] = довжина найбільшого початку fb, що збігається з кінцем fb[0..i].
int pref[N];


int main() {
   int n;


   cin >> n;
   for (int i = 0; i < n; i++) {
       cin >> a[i][0] >> a[i][1];
   }
   for (int i = 0; i < n; i++) {
       cin >> b[i][0] >> b[i][1];
   }


   build(a, n, fa);
   build(b, n, fb);


   pref[0] = 0;
   for (int i = 1; i < n; i++) {
       int k = pref[i - 1];
       // Вимога 9: цикл while, повторюється, поки не знайдемо збіг або k не стане 0.
       while (k > 0 && !same(fb[i], fb[k])) {
           k = pref[k - 1];
       }
       if (same(fb[i], fb[k])) {
           k++;
       }
       pref[i] = k;
   }


   int k = 0;
   int i = 0;
   while (i < 2 * n) {
       Feature t = fa[i % n];
       while (k > 0 && !same(t, fb[k])) {
           k = pref[k - 1];
       }
       if (same(t, fb[k])) {
           k++;
       }
       if (k == n) {
           cout << i - n + 2 << endl;
           return 0;
       }
       i++;
   }


   return 0;
}
