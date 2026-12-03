#include <iostream>
#include <algorithm>

using namespace std;

void printSet(const int s[], int size) {
    cout << size << endl;
    if (size > 0) {
        for (int i = 0; i < size; i++) {
            cout << s[i];
            if (i + 1 < size) {
                cout << " ";
            }
        }
        cout << endl;
    }
}

int main() {
    int n;
    if (!(cin >> n)) return 0;
    int a[100];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int m;
    cin >> m;
    int b[100];
    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }

    // 1. Сортування масивів та прибирання дублікати
    sort(a, a + n);
    sort(b, b + m);

    int result[200];
    int* endResult;

    // 1. Різниця N - M
    endResult = set_difference(a, a + n, b, b + m, result);
    printSet(result, endResult - result);

    // 2. Різниця M - N
    endResult = set_difference(b, b + m, a, a + n, result);
    printSet(result, endResult - result);

    // 3. Перетин
    endResult = set_intersection(a, a + n, b, b + m, result);
    printSet(result, endResult - result);

    // 4. Об'єднання
    endResult = set_union(a, a + n, b, b + m, result);
    printSet(result, endResult - result);

    // 5. Симетрична різниця
    endResult = set_symmetric_difference(a, a + n, b, b + m, result);
    printSet(result, endResult - result);

    return 0;
}