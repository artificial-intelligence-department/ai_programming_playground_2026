#include <iostream>
#include <string>

using namespace std;

long long C[65][65];
int lucky[4] = {4, 7, 44, 47};

// Функція рахує, скількома способами можна дописати решту числа
long long count_ways(int rem, int changes) {
    long long ways = 0;
    for (int i = 0; i < 4; i++) {
        int needed = lucky[i] - changes;
        if (needed >= 0 && needed <= rem) {
            ways = ways + C[rem][needed];
        }
    }
    return ways;
}

int main() {
    // 1. Заповнюємо таблицю комбінацій (трикутник Паскаля)
    for (int i = 0; i <= 50; i++) {
        C[i][0] = 1;
        C[i][i] = 1;
        for (int j = 1; j < i; j++) {
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
        }
    }

    long long n;
    cin >> n;

    // 2. Шукаємо, скільки цифр (L) буде у нашому числі
    int L = 1;
    while (true) {
        // множимо на 2, бо число може починатися з '4' або з '7'
        long long total = 2 * count_ways(L - 1, 0); 
        
        if (n <= total) {
            break; // знайшли потрібну довжину!
        }
        n = n - total;
        L++;
    }

    // 3. Будуємо відповідь по одній цифрі зліва направо
    string ans = "";
    int changes = 0; // скільки змін цифр вже відбулося

    for (int i = 0; i < L; i++) {
        int rem = L - 1 - i; // скільки цифр залишиться після поточної

        // Перевіряємо, скільки буде змін, якщо зараз поставимо '4'
        int changes_if_4 = changes;
        if (i > 0 && ans[i - 1] != '4') {
            changes_if_4++;
        }

        // Скільки є хороших чисел, якщо на це місце поставити '4'
        long long ways_4 = count_ways(rem, changes_if_4);

        if (n <= ways_4) {
            ans = ans + '4';
            changes = changes_if_4;
        } else {
            // Якщо числа з '4' закінчилися, ставимо '7'
            n = n - ways_4;
            if (i > 0 && ans[i - 1] != '7') {
                changes++;
            }
            ans = ans + '7';
        }
    }

    cout << ans << endl;

    return 0;
}