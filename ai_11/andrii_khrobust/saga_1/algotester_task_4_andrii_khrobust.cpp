//сапер №2042
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    char a[100000];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (const char* p = a; p < a + n; p++) {//критерій №17 вказівники для надання доступу до сусідніх клітинок
        if (*p == '*') {
            cout << '*';
        } else {
            int count = 0;
            if (p > a && *(p - 1) == '*') {
                count++;
            }
            if (p < a + n - 1 && *(p + 1) == '*') {
                count++;
            }
            cout << count;
        }
    }
    return 0;
}