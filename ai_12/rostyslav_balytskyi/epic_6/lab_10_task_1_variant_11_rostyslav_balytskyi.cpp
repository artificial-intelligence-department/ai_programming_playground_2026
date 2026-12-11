// Лабораторна робота № 10, варіант 11
// Двонаправлений список, ключове поле - char* (рядок символів).
// Завдання: знищити елемент із заданим ключем, додати елемент із зазначеним номером.
#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

// Вузол двонаправленого списку: ключ - динамічний рядок
struct Node {
    char *key;
    Node *prev;
    Node *next;
};

// Список: розмір, перший і останній елементи
struct DblList {
    int size;
    Node *head;
    Node *tail;
};

// Копія рядка у динамічній пам'яті
char *copyKey(const char *src) {
    char *dst = new char[strlen(src) + 1];
    strcpy(dst, src);
    return dst;
}

// 1. Створення (порожнього) списку
DblList *createList() {
    DblList *list = new DblList;
    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    return list;
}

// Додавання елемента в кінець списку (використовується під час формування)
void pushBack(DblList *list, const char *key) {
    Node *node = new Node;
    node->key = copyKey(key);
    node->next = NULL;
    node->prev = list->tail;
    if (list->tail != NULL) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
}

// Отримання елемента за номером (нумерація з 1); NULL, якщо номер некоректний
Node *getNth(const DblList *list, int number) {
    if (number < 1 || number > list->size) {
        return NULL;
    }
    Node *p = list->head;
    for (int i = 1; i < number; i++) {
        p = p->next;
    }
    return p;
}

// 2. Додавання елемента із заданим номером: після вставки елемент стає number
// Дозволені номери від 1 до size + 1 
bool insertAt(DblList *list, int number, const char *key) {
    if (number < 1 || number > list->size + 1) {
        return false;
    }
    if (number == list->size + 1) {
        pushBack(list, key);
        return true;
    }
    Node *after = getNth(list, number);   // елемент, який опиниться після нового
    Node *node = new Node;
    node->key = copyKey(key);
    node->next = after;
    node->prev = after->prev;
    if (after->prev != NULL) {
        after->prev->next = node;
    } else {
        list->head = node;                // вставка на початок
    }
    after->prev = node;
    list->size++;
    return true;
}

// 3. Знищення елемента із заданим ключем 
bool deleteByKey(DblList *list, const char *key) {
    Node *p = list->head;
    while (p != NULL && strcmp(p->key, key) != 0) {
        p = p->next;
    }
    if (p == NULL) {
        return false;
    }
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        list->head = p->next;
    }
    if (p->next != NULL) {
        p->next->prev = p->prev;
    } else {
        list->tail = p->prev;
    }
    delete[] p->key;
    delete p;
    list->size--;
    return true;
}

// 4. Вивід списку
void printList(const DblList *list) {
    if (list->head == NULL) {
        cout << "Список порожній!" << endl;
        return;
    }
    const Node *p = list->head;
    do {
        cout << p->key << " ";
        p = p->next;
    } while (p != NULL);
    cout << "(елементів: " << list->size << ")" << endl;
}

// 5. Знищення списку
void destroyList(DblList *&list) {
    Node *p = list->head;
    while (p != NULL) {
        Node *next = p->next;
        delete[] p->key;
        delete p;
        p = next;
    }
    delete list;
    list = NULL;
}

int main() {
    const int MAXLEN = 100;
    DblList *list = createList();

    int n;
    cout << "Кількість елементів у списку: ";
    if (!(cin >> n) || n < 0) {
        cout << "Помилка: потрібно ціле невід'ємне число." << endl;
        destroyList(list);
        return 0;
    }
    char word[MAXLEN];
    for (int i = 1; i <= n; i++) {
        cout << "Ключ елемента " << i << ": ";
        cin >> setw(MAXLEN) >> word;
        pushBack(list, word);
    }
    cout << "Сформований список: ";
    printList(list);

    // Знищення елемента із заданим ключем
    cout << "Ключ елемента, який треба знищити: ";
    cin >> setw(MAXLEN) >> word;
    if (deleteByKey(list, word)) {
        cout << "Елемент \"" << word << "\" знищено." << endl;
    } else {
        cout << "Елемента з ключем \"" << word << "\" у списку немає." << endl;
    }
    cout << "Список після знищення: ";
    printList(list);

    // Додавання елемента із заданим номером
    int number;
    cout << "Номер, на який додати елемент: ";
    cin >> number;
    cout << "Ключ нового елемента: ";
    cin >> setw(MAXLEN) >> word;
    if (insertAt(list, number, word)) {
        cout << "Елемент \"" << word << "\" додано на позицію " << number << "." << endl;
    } else {
        cout << "Некоректний номер: допустимо від 1 до " << list->size + 1 << "." << endl;
    }
    cout << "Список після додавання: ";
    printList(list);

    destroyList(list);
    cout << "Список знищено." << endl;
    return 0;
}