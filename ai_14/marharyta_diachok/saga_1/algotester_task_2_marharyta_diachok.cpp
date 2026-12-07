/*  
Задача: Self Practice Work (Algotester). Завдання: №2. 
Автор: Дячок Маргарита. 
Група: ШІ-14 
*/ 
#include <iostream>

using namespace std;

int cost(int bananas, int lemyru, int lemyru2) {/*використано вимогу 13: в коді використано параметри та аргументи функції.
Тут: використано функцію з параметрами, до якої передаються аргументи для здійснення обчислень*/
    int r = bananas % lemyru2;
    int change = lemyru - lemyru2;
    if (change < 0) change = -change;
    int banana_cost = r;
    if (lemyru2 - r < banana_cost) banana_cost = lemyru2 - r; 
    return change + banana_cost;
}

int main() {
    int bananas, lemyru; /*використано вимогу 1: в коді використана як мінімум одна цілочисельна змінна.
    Тут: використано цілочисельні змінні для зберігання вхідних даних та результатів обчислень*/
    cin >> bananas >> lemyru;

    int best = cost(bananas, lemyru, 1);
    for (int lemyru2 = 2; lemyru2 <= bananas + lemyru; lemyru2++) {
        int c = cost(bananas, lemyru, lemyru2);
        if (c < best) best = c; /*використано вимогу 5: в коді використані умовні оператори та розгалуження.
        Тут: використано умовний оператор для порівняння значень та оновлення результату*/
    }

    cout << best << endl;
    return 0;
}