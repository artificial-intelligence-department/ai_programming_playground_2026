// Sofiia Lis AI-11 Saga 1, task 6 "Остання проблема"
#include <iostream>

using namespace std;

// 4. Використала цілочисельну константу
const int MAXN = 1000000;
// 6. Використала одновимірний масив
bool isComposite[MAXN + 1];

int main() {
    int n;
    cin >> n;
    if (n < 4) {
        cout << "-1" << endl;
        return 0;
    }
    isComposite[0] = isComposite[1] = true;
    for(int i = 2; (long long)i * i <= n; i++) {
        if (isComposite[i]) {
            // 11. Використала оператор continue
            continue;
        }
        for(int j = i * i; j <= n; j += i) {
            isComposite[j] = true;
        }
    }

    int answer = -1;
    // 17. Використала вказівники
    int * pAnswer = &answer;
    int p = 2;

    // 8. Використала цикл do while для перебору першого доданка
    do{
        if(!isComposite[p] && !isComposite[n - p]) {
            *pAnswer = p;
            // 11. Використала оператор break
            break;
        }
        p++;
    }
    while (p <= n - 2);

    if (*pAnswer != -1) {
        cout << *pAnswer << "+" << n - *pAnswer << endl;
    }
    else {
        cout << -1 << endl;
    }
    return 0;
}