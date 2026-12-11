#include <iostream>
#include <string>
using namespace std;

int main() {
    int x, n, k;
    cin >> x >> n >> k;

    int count = 0;
    int carry = 0;
    string answer;

    for (int i = 0; i < n + k - 1; i++) {
        if (i < n && i < k) {
            count++;
        } else if (i >= n && i >= k) {
            count--;
        }

        int sum = x * count + carry;
        answer += char('0' + sum % 10);
        carry = sum / 10;
    }

    if (carry > 0) {
        cout << carry;
    }

    int i = int(answer.size()) - 1;

    // Цикл while виводить цифри з кінця рядка, бо під час додавання їх записали від молодшої до старшої.
    while (i >= 0) {
        cout << answer[i];
        i--;
    }

    cout << '\n';
    return 0;
}