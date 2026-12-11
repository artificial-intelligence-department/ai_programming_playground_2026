// Self Practice. Відновіть рядок. Сергій Юрченко, ШІ-13.
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<int> order(n);
    // Ранг порожнього суфікса rank[n + 1] залишається нульовим.
    vector<int> rank(n + 2, 0);
    for (int i = 0; i < n; ++i) {
        cin >> order[i];
        rank[order[i]] = i + 1;
    }

    string answer(n, 'a');
    char letter = 'a';
    for (int i = 1; i < n; ++i) {
        int previous = order[i - 1];
        int current = order[i];
        // Якщо хвости стоять у зворотному порядку, перша літера має зрости.
        if (rank[previous + 1] > rank[current + 1]) {
            if (letter == 'z') {
                cout << "-1\n";
                return 0;
            }
            ++letter;
        }
        answer[current - 1] = letter;
    }

    cout << answer << '\n';
    return 0;
}
