// 0003 - Офісна Вулиця. Частина 1

#include <iostream>
#include <algorithm>

using namespace std;

struct Office {
    int len;
    int id;
};

Office offices[100005];

bool cmp(Office a, Office b) {
    return a.len < b.len;
}

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> offices[i].len;
        offices[i].id = i + 1;
    }

    sort(offices, offices + n, cmp);

    int i = 0;
    // Критерій 8: цикл do while для виведення оптимального порядку номерів компаній
    do {
        if (i > 0) cout << " ";
        cout << offices[i].id;
        i++;
    } while (i < n);
    cout << endl;

    return 0;
}