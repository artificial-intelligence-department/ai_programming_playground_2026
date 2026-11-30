/*
    Задача: Лабораторна робота №10. Варіант №25
    Автор: Ільницька Софія
    Група: ШІ-14
*/
#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;

// Структура одного вузла списку
struct Node { char *key; Node *next; Node *prev; };
// Структура двозв'язного списку
struct List { Node *head; Node *tail; };

// Створення нового вузла
Node *createNode(const char *key) {
    Node *node = new Node;
    // Виділяємо пам'ять для рядка
    node->key = new char[strlen(key) + 1];
    strcpy(node->key, key);

    node->next = NULL;
    node->prev = NULL;

    return node;
}

// 1. Створення списку
List createList(int n) {
    List list;
    list.head = NULL;
    list.tail = NULL;

    char key[100];

    for (int i = 0; i < n; i++) {
        cout << "Введіть елемент " << i + 1 << ": ";
        if (!(cin >> setw(100) >> key)) {
            break;
        }

        Node *node = createNode(key);

        // Якщо список порожній
        if (list.head == NULL) {
            list.head = node;
            list.tail = node;
        } else {
            // Додаємо вузол у кінець списку
            node->prev = list.tail;
            list.tail->next = node;
            list.tail = node;
        }
    }

    return list;
}

// 2. Друк списку
void printList(const List &list) {
    if (list.head == NULL) {
        cout << "Список порожній." << endl;
        return;
    }

    Node *current = list.head;

    while (current != NULL) {
        cout << current->key << " ";
        current = current->next;
    }

    cout << endl;
}

// 3. Видалення елемента із заданим ключем
void deleteByKey(List &list, const char *key) {
    Node *current = list.head;

    // Шукаємо елемент із заданим ключем
    while (current != NULL && strcmp(current->key, key) != 0) {
        current = current->next;
    }

    // Якщо елемент не знайдено
    if (current == NULL) {
        cout << "Елемент не знайдено." << endl;
        return;
    }

    // Змінюємо вказівник попереднього вузла
    if (current->prev != NULL) {
        current->prev->next = current->next;
    } else {
        list.head = current->next;
    }

    // Змінюємо вказівник наступного вузла
    if (current->next != NULL) {
        current->next->prev = current->prev;
    } else {
        list.tail = current->prev;
    }

    // Звільняємо пам'ять рядка та вузла
    delete[] current->key;
    delete current;
}

// 4. Додавання K елементів перед заданим номером
void insertBefore(List &list, int number, int k) {
    if (number < 1 || k < 1) {
        cout << "Некоректні дані." << endl;
        return;
    }

    Node *current = list.head;

    // Знаходимо вузол із заданим номером
    for (int i = 1; i < number && current != NULL; i++) {
        current = current->next;
    }
    // Перевіряємо, чи існує такий елемент
    if (current == NULL) {
        cout << "Такого номера немає." << endl;
        return;
    }

    char key[100];
    for (int i = 0; i < k; i++) {
        cout << "Введіть новий елемент " << i + 1 << ": ";
        if (!(cin >> setw(100) >> key)) {
            return;
        }

        Node *node = createNode(key);

        // Встановлюємо вказівники нового вузла
        node->next = current;
        node->prev = current->prev;

        // Змінюємо вказівник попереднього вузла
        if (current->prev != NULL) {
            current->prev->next = node;
        } else {
            list.head = node;
        }
        // Новий вузол стає попереднім для current
        current->prev = node;
    }
}

// 5. Повне видалення списку
void freeList(List &list) {
    Node *current = list.head;

    while (current != NULL) {
        // Зберігаємо адресу наступного вузла
        Node *next = current->next;

        // Звільняємо пам'ять
        delete[] current->key;
        delete current;

        current = next;
    }

    list.head = NULL;
    list.tail = NULL;
}

int main() {
    int n;

    cout << "Введіть кількість елементів списку: ";
    if (!(cin >> n) || n < 0) {
        cout << "Некоректна кількість елементів." << endl;
        return 0;
    }

    List list = createList(n);

    cout << "\nПочатковий список: ";
    printList(list);

    // Видалення елемента за ключем
    char key[100];

    cout << "\nВведіть ключ елемента для видалення: ";
    if (!(cin >> setw(100) >> key)) {
        freeList(list);
        return 0;
    }

    deleteByKey(list, key);

    cout << "Список після видалення: ";
    printList(list);

    // Додавання K елементів
    int number, k;

    cout << "\nПеред яким номером додати елементи? ";
    if (!(cin >> number)) {
        freeList(list);
        return 0;
    }

    cout << "Скільки елементів додати? ";
    if (!(cin >> k)) {
        freeList(list);
        return 0;
    }

    insertBefore(list, number, k);

    cout << "Список після додавання: ";
    printList(list);

    freeList(list);// Повне звільнення пам'яті

    cout << "\nПісля знищення списку: ";
    printList(list);

    return 0;
}