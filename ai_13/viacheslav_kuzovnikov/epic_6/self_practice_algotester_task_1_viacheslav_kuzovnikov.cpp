/*
Дужки і Нобелівська премія
Кузовніков В'ячеслав
Ші-13
*/

#include <iostream>
#include <cstring>

using namespace std;

struct Bracket {
    char type;      // '(' або '['
    int open_pos;   // 1-індексована позиція відкриваючої дужки
    int close_pos;  // 1-індексована позиція закриваючої дужки
    bool done;      // чи вже обчислена ця пара дужок
};

Bracket nodes[1005];
int node_count = 0;

// Рекурсивне обчислення всіх дужок усередині дужки u, а потім самої u
void evaluate(int u) {
    if (nodes[u].done) return;

    // 1. Спочатку обчислюємо всі квадратні дужки всередині u (зліва направо)
    for (int v = 1; v < node_count; v++) {
        if (!nodes[v].done && nodes[v].type == '[' &&
            nodes[u].open_pos < nodes[v].open_pos &&
            nodes[v].close_pos < nodes[u].close_pos) {
            evaluate(v);
        }
    }

    // 2. Потім обчислюємо всі круглі дужки всередині u (зліва направо)
    for (int v = 1; v < node_count; v++) {
        if (!nodes[v].done && nodes[v].type == '(' &&
            nodes[u].open_pos < nodes[v].open_pos &&
            nodes[v].close_pos < nodes[u].close_pos) {
            evaluate(v);
        }
    }

    // 3. Обчислюємо саму дужку u (якщо це не фіктивний корінь 0)
    nodes[u].done = true;
    if (u != 0) {
        cout << nodes[u].open_pos << " " << nodes[u].close_pos << "\n";
    }
}

int main() {
    char s[1005];
    if (!cin.getline(s, 1005)) return 0;

    int len = strlen(s);

    // Фіктивний корінь 0, який охоплює весь вираз
    nodes[0].type = 'R';
    nodes[0].open_pos = 0;
    nodes[0].close_pos = len + 1;
    nodes[0].done = false;
    node_count = 1;

    // Стек на базі звичайного масиву для перевірки правильності дужок
    int st[1005];
    int top = -1;

    for (int i = 0; i < len; i++) {
        if (s[i] == '(' || s[i] == '[') {
            int id = node_count++;
            nodes[id].type = s[i];
            nodes[id].open_pos = i + 1;
            nodes[id].close_pos = 0;
            nodes[id].done = false;
            st[++top] = id;
        } 
        else if (s[i] == ')' || s[i] == ']') {
            if (top < 0) {
                cout << "NO\n";
                return 0;
            }
            char expected = (s[i] == ')') ? '(' : '[';
            if (nodes[st[top]].type != expected) {
                cout << "NO\n";
                return 0;
            }
            nodes[st[top]].close_pos = i + 1;
            top--;
        }
    }

    if (top != -1) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";
    evaluate(0);

    return 0;
}