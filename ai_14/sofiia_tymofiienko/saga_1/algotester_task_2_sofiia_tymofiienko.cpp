#include <iostream>
#include <cmath>
using namespace std;
// Вимога 16: своя структура даних — об'єднує поточну координату фішки та межі всього відвіданого маршруту (minpos і maxpos)
struct Route{
    long long curr;
    long long minpos;
    long long maxpos;
};
// Вимога 17 (також 12, 13): функція з параметром-вказівником r на структуру Route, яка змінює її поля напряму в пам'яті через оператор ->
void update(Route* r, long long step){
    r->curr +=step;
    if (r->curr < r->minpos) r->minpos=r->curr;
    if (r->curr > r->maxpos) r->maxpos=r->curr;
}
int main(){
int n;
cin>>n;
Route game={0, 0, 0};
if (n>1){
    int i=1;
// Вимога 8: цикл do while — послідовне зчитування та обробка всіх n - 1 відстаней між сусідніми точками
    do {
        long long a;
        cin>>a;
// Вимога 11 (continue): пропуск поточної ітерації, якщо число між точками дорівнює 0 і позиція фішки не змінюється
        if (a==0){
            i++;
            continue;
        }update (&game, a);
        i++;
// Вимога 11 (break): достроковий вихід із циклу після обробки всіх n - 1 кроків
        if (i>=n) break;
    }while (i<n);
}
// Вимога 14: математична функція abs() з бібліотеки <cmath> — обчислення модуля відстаней від старту до крайніх меж маршруту
long long left_dist = abs(game.minpos);
long long right_dist = abs(game.maxpos);
long long extra = left_dist;
if (right_dist < extra){
    extra = right_dist;
}
cout << (game.maxpos - game.minpos) + extra;
    return 0;
}
