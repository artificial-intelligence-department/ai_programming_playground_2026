// Алготестер 2: Дороги та міста
// Поліщук Вероніка

#include <iostream>
using namespace std;

// Структура для одного міста
struct City {
    int parent; // "головне" місто його компоненти
};

City c[100001]; // масив міст 

// знаходимо головне місто компоненти
int find(int x) {
    while (c[x].parent != x) {
        c[x].parent = c[c[x].parent].parent; // скорочуємо шлях
        x = c[x].parent;
    }
    return x;
}

int main() {
    int n, m;
    cin >> n >> m;

    // спочатку кожне місто це окрема компонента
    for (int i = 1; i <= n; i++) c[i].parent = i;

    int count = n; // кількість компонент

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        int ra = find(a); // головне місто для a
        int rb = find(b); // головне місто для b

        // якщо міста в різних компонентах, об'єднуємо їх
        if (ra != rb) {
            c[ra].parent = rb;
            count--; // компонент стало на одну менше
        }

        cout << count << "\n"; // виводимо кількість після цієї дороги
    }
}