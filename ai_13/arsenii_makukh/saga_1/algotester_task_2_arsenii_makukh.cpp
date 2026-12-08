// Замовлення від квітникарів

#include <iostream>

using namespace std;

int main() {
    const int SIZE = 100;   // 4. const int: розмір масивів (максимальні n і m за умовою)
    int n, m;

    if (!(cin >> n >> m) || n < 1 || n > SIZE || m < 1 || m > SIZE) {
        return 1;
    }

    int flowers[SIZE][SIZE];    // 7. двовимірний масив: кількість квітів на кожній ділянці поля
    int rows[SIZE] = {0};   // 6. одновимірні масиви: суми квітів по рядках і по стовпцях
    int cols[SIZE] = {0};
    int i = 0;

    while (i < n) {    // 9. while: зчитування рядків поля
        for (int j = 0; j < m; j++) {   // 10. for: зчитування елементів поточного рядка
            if (!(cin >> flowers[i][j]) || flowers[i][j] < 0 || flowers[i][j] > 1000) {
                return 1;
            }

            rows[i] += flowers[i][j];
            cols[j] += flowers[i][j];
        }

        i++;
    }

    int maxFlowers = 0;

    for (int i = 0; i < n; i++) {   // 10. вкладені цикли for: перебір усіх пар (рядок, стовпець)
        for (int j = 0; j < m; j++) {
            int sum = rows[i] + cols[j] - flowers[i][j];    // 14. клітинка на перетині враховується двічі, тому віднімаємо її один раз

            if (sum > maxFlowers) {    // 5. умовний оператор: пошук максимуму
                maxFlowers = sum;
            }
        }
    }

    cout << maxFlowers << endl;

    return 0;
}
