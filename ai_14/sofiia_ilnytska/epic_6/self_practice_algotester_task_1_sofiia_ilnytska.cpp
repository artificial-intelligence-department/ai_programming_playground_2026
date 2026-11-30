/*
   Задача: Яблука (алготестер)
   Ільницька Софія
   Група ШІ-14
*/
#include <iostream>
using namespace std;

// Структура для зберігання інформації про корзину
struct Basket { long long apples; long long price; long long cheapest; };

int main() {
    int n;
    long long b;
    cin >> n;

    Basket *a = new Basket[n];

    // Введення початкової кількості яблук
    for (int i = 0; i < n; i++) {
        cin >> a[i].apples;
    }

    cin >> b;  // Вартість одного перформансу

    // Введення цін та встановлення початкових мінімумів
    for (int i = 0; i < n; i++) {
        cin >> a[i].price;
        a[i].cheapest = a[i].price;
    }

    long long answer = -1;  // Мінімальна вартість ще не визначена

    // Перебір від 0 до n-1 перформансів, оскільки далі ціни повторюються
    for (int k = 0; k < n; k++) {
        long long sum = k * b;  // Загальна вартість перформансів

        // Перебір усіх початкових груп яблук
        for (int i = 0; i < n; i++) {
            // Нова позиція яблук з урахуванням циклічного переміщення
            int j = (i + k) % n;

            // Запам'ятовуємо нову ціну, якщо вона нижча за попередній мінімум
            if (a[j].price < a[i].cheapest) {
                a[i].cheapest = a[j].price;
            }

            // Додаємо вартість групи яблук за найвигіднішою ціною
            sum += a[i].apples * a[i].cheapest;
        }

        // Зберігаємо першу обчислену або нову меншу загальну вартість
        if (answer == -1 || sum < answer) {
            answer = sum;
        }
    }

    cout << answer;
    delete[] a; 

    return 0;
}