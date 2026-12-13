/*  
Задача: Self Practice Work (Algotester). Завдання: №3. 
Автор: Дячок Маргарита. 
Група: ШІ-14 
*/ 

#include <iostream>

using namespace std;

const int N = 100005; /*використано вимогу 4: в коді використана як мінімум одна цілочисельна константа.
Тут: використано цілочисельну константу для задання сталого значення розміру масиву, яке не змінюється під час роботи програми*/

int head[N];
int room[2 * N][2]; /*використано вимогу 7: в коді використаний двовимірний масив.
Тут: використано двовимірний масив для зберігання даних про проходи між кімнатами: у стовпці 0 записано, в яку кімнату веде прохід, 
а у стовпці 1 записано номер наступного проходу зі списку цієї ж кімнати.*/
int prohody[N];
bool removed[N];
int unprocessed[N];

int main() {

int n;
cin >> n;

for (int i = 1; i <= n; i++) head[i] = -1;

int count = 0;
for (int i = 0; i < n; i++) {
    int x, y;
    cin >> x >> y;
    room[count][0] = y; room[count][1] = head[x]; head[x] = count; count++;
    room[count][0] = x; room[count][1] = head[y]; head[y] = count; count++;
    prohody[x]++;
    prohody[y]++;
}

int first = 0, last = 0;
for (int i = 1; i <= n; i++) {
    if (prohody[i] == 1) {
        unprocessed[last] = i;
        last++;
    }
}

while (first < last) { /*використано вимогу 9: в коді використаний while цикл.
Тут: для послідовного видалення «тупикових» кімнат з одним проходом із черги,
поки залишаються неперевірені кімнати.*/
    int cur = unprocessed[first];
    first++;
    removed[cur] = true;
    for (int j = head[cur]; j != -1; j = room[j][1]) {
        int adjacent = room[j][0];
        if (!removed[adjacent]) {
            prohody[adjacent]--;
            if (prohody[adjacent] == 1) {
                unprocessed[last] = adjacent;
                last++;
            }
        }
    }
}

int k = 0;
for (int i = 1; i <= n; i++) if (!removed[i]) k++;

cout << k << "\n";
for (int i = 1; i <= n; i++) if (!removed[i]) cout << i << " ";
    cout << "\n";

    return 0;
}