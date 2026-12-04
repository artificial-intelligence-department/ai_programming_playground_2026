// 1006 Дужки і Нобелівська премія
#include <iostream>
#include <cstring>

using namespace std;

// Інформація про одну пару дужок у виразі
struct Bracket {
    int openPos;
    int closePos;
    char type;
};

Bracket nodes[300];
bool done[300];
int total = 0;

// Рекурсивний вивід пар дужок у порядку їх обчислення
void printOrder(int u) {
    // Спочатку всі необчислені квадратні дужки всередині u зліва направо
    for (int i = 1; i <= total; i++) {
        if (!done[i] && nodes[i].type == '[' &&
            nodes[i].openPos > nodes[u].openPos && nodes[i].closePos < nodes[u].closePos) {
            printOrder(i);
        }
    }
    // Потім усі необчислені круглі дужки всередині u зліва направо
    for (int i = 1; i <= total; i++) {
        if (!done[i] && nodes[i].type == '(' &&
            nodes[i].openPos > nodes[u].openPos && nodes[i].closePos < nodes[u].closePos) {
            printOrder(i);
        }
    }
    // Після обчислення всього всередині виводимо саму пару
    if (u != 0) {
        done[u] = true;
        cout << nodes[u].openPos << ' ' << nodes[u].closePos << endl;
    }
}

int main() {
    char s[300];
    cin.getline(s, 300);

    int st[300];
    int top = 0;

    int len = strlen(s);
    nodes[0] = {0, len + 1, ' '};   // фіктивний корінь, який охоплює весь рядок

    for (int i = 0; i < len; i++) {
        if (s[i] == '(' || s[i] == '[') {
            total++;
            nodes[total].openPos = i + 1;
            nodes[total].type = s[i];
            done[total] = false;
            st[top++] = total;
        } else if (s[i] == ')' || s[i] == ']') {
            if (top == 0) {
                cout << "NO" << endl;
                return 0;
            }
            int cur = st[top - 1];
            if ((s[i] == ')' && nodes[cur].type != '(') ||
                (s[i] == ']' && nodes[cur].type != '[')) {
                cout << "NO" << endl;
                return 0;
            }
            nodes[cur].closePos = i + 1;
            top--;
        }
    }

    if (top != 0) {
        cout << "NO" << endl;
        return 0;
    }

    cout << "YES" << endl;
    printOrder(0);

    return 0;
}