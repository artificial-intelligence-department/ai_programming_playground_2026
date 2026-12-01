/*
   Задача: Дороги та міста (алготестер)
   Ільницька Софія
   Група ШІ-14
*/
#include <iostream>
using namespace std;

// Вузол однозв'язного списку
struct Node { int city; Node *next; };

// Компонента зв'язності
struct Component { Node *head; Node *tail; int size; };

int main() {
    int n, m;
    cin >> n >> m;

    Component *components = new Component[n + 1];

    // Масив номерів компонент, до яких належать міста
    int *group = new int[n + 1];

    // Спочатку кожне місто утворює окремий список
    for (int i = 1; i <= n; i++) {
        Node *node = new Node;
        node->city = i;
        node->next = NULL;

        // Єдиний вузол є одночасно початком і кінцем списку
        components[i].head = node;
        components[i].tail = node;
        components[i].size = 1;

        group[i] = i;  // Місто належить до власної компоненти
    }

    int count = n;  // Початкова кількість компонент

    // Послідовна обробка всіх побудованих доріг
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        // Визначаємо номери компонент двох міст
        int x = group[a];
        int y = group[b];

        // Об'єднуємо списки, лише якщо компоненти різні
        if (x != y) {
            // Міняємо номери компонент місцями, щоб x був більшим списком
            if (components[x].size < components[y].size) {
                int temp = x;
                x = y;
                y = temp;
            }

            // Починаємо обхід меншого списку
            Node *current = components[y].head;

            // Оновлюємо належність усіх міст меншої компоненти
            while (current != NULL) {
                group[current->city] = x;
                current = current->next;
            }

            // Приєднуємо початок меншого списку до кінця більшого
            components[x].tail->next = components[y].head;

            // Оновлюємо кінець та розмір об'єднаного списку
            components[x].tail = components[y].tail;
            components[x].size += components[y].size;

            // Очищуємо поля приєднаної компоненти без видалення її вузлів
            components[y].head = NULL;
            components[y].tail = NULL;
            components[y].size = 0;

            count--;  // Дві компоненти перетворилися на одну
        }

        // Виведення кількості компонент після кожної дороги
        cout << count << '\n';
    }

    // Перебір усіх компонент для звільнення пам'яті
    for (int i = 1; i <= n; i++) {
        Node *current = components[i].head;

        while (current != NULL) {
            Node *temp = current;
            current = current->next;
            delete temp;   
        }
    }

    // Звільнення пам'яті динамічних масивів
    delete[] components;
    delete[] group;
    return 0;
}