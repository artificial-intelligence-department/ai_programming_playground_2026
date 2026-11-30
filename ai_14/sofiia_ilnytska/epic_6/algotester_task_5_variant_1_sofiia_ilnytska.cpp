/*
    Задача: Алготестер. Лабораторна №5. Варіант 1.
    Автор: Ільницька Софія
    Група: ШІ-14
*/
#include <iostream>
using namespace std;

int main() {
    unsigned long long s;
    int n;

    cin >> s;
    cin >> n;

    // Виконуємо всі заклинання
    for (int t = 0; t < n; t++) {
        int x, y;
        cin >> x >> y;

        // Проходимо по всіх клітинках дошки
        for (int i = 1; i <= 8; i++) {
            for (int j = 1; j <= 8; j++) {

                // Якщо клітинка належить рядку або стовпцю
                if (i == x || j == y) {

                    // Знаходимо номер біта
                    int k = (i - 1) * 8 + (j - 1);

                    // Змінюємо стан клітинки
                    unsigned long long mask = 1ULL << k;  // обчислюємо 2^k

                    if ((s & mask) == 0) {
                        s = s + mask;  // Вмикаємо кулю
                    } else {
                        s = s - mask;  // Вимикаємо кулю
                    }               
                }
            }
        }
    }

    cout << s;

    return 0;
}
