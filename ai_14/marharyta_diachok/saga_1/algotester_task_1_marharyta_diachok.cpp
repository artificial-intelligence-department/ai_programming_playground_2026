/*  
Задача: Self Practice Work (Algotester). Завдання: №1. 
Автор: Дячок Маргарита. 
Група: ШІ-14 
*/ 

#include <iostream>
#include <iomanip>
using namespace std;

const int MAXN = 105;
const int MAXS = 6 * MAXN;

void nextRow(float *prev, float *cur, int k) { /*використано вимогу 17: в коді використано вказівники.
Тут: параметри prev та cur передаються у функцію nextRow як вказівники на рядки масиву, 
а доступ до елементів здійснюється через розіменування вказівників та адресну арифметику.*/
for (int s = k; s <= 6 * k; s++) {
    float sum = 0.0;
    for (int top = 1; top <= 6; top++) {
        if (s - top >= 0) sum += *(prev + s - top);
    }
    *(cur + s) = sum / 6.0;
    }
}

float sumRange(float *row, int left, int right, int maxSum) {
float total = 0.0;
float *ptr = row + left;
for (int s = left; s <= right; s++) {
    if (s >= 0 && s <= maxSum) total += *ptr;
    ptr++;
}
    return total;
}

float p[MAXN][MAXS + 1];

int main() {
int n, left, right;
cin >> n;
cin >> left >> right;

p[0][0] = 1.0;

for (int k = 1; k <= n; k++) {
    nextRow(p[k - 1], p[k], k);
}

float result = sumRange(p[n], left, right, 6 * n); /*використано вимогу 2: в коді використана як мінімум одна дійсна змінна.
Тут: змінна result типу float приймає кінцевий результат обчислення ймовірності у вигляді дійсного числа для подальшого виведення на екран.*/

cout << fixed << setprecision(8) << result << endl;

    return 0;
}