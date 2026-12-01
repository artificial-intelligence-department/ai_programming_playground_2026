//Фокус

#include <iostream>
using namespace std;

// Структура для одного вузла дерева
struct Node {
    int l;   // номер лівого 
    int r;   // номер правого
    int cnt; // скільки чисел потрапило в цей вузол
};

Node t[3200000]; // масив вузлів
int total = 1;   // кількість створених вузлів 

const int MAXV = 1000000000; // найбільше можливе число

// додаємо число x в дерево
void add(int x) {
    int cur = 1; // починаємо з кореня
    int lo = 0, hi = MAXV;
    t[cur].cnt++;

    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (x <= mid) { // йдемо вліво
            if (t[cur].l == 0) t[cur].l = ++total; // створюємо вузол, якщо його немає
            cur = t[cur].l;
            hi = mid;
        } else {// йдемо вправо
            if (t[cur].r == 0) t[cur].r = ++total;
            cur = t[cur].r;
            lo = mid + 1;
        }
        t[cur].cnt++; // у цьому вузлі стало на одне число більше
    }
}

// скільки чисел лежить на відрізку [l, r]
int ask(int node, int lo, int hi, int l, int r) {
    if (node == 0 || r < lo || hi < l) return 0;  // вузла немає або відрізки не перетинаються
    if (l <= lo && hi <= r) return t[node].cnt;   // вузол повністю всередині запиту

    int mid = (lo + hi) / 2;
    return ask(t[node].l, lo, mid, l, r) + ask(t[node].r, mid + 1, hi, l, r);
}

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x;

        // пропускаємо пробіли після першого числа
        while (cin.peek() == ' ') cin.get();

        if (cin.peek() >= '0' && cin.peek() <= '9') {
            // в рядку є друге число - це запит про проміжок (x, y)
            cin >> y;
            int l = x + 1; // проміжок відкритий, тому
            int r = y - 1; // беремо [x+1, y-1]

            if (l > r) cout << 0 << "\n";
            else cout << ask(1, 0, MAXV, l, r) << "\n";
        } else {
            // в рядку тільки одне число - запам'ятовуємо його
            add(x);
        }
    }
}