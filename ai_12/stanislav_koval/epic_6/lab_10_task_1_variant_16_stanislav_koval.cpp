#include <iostream>
#include <cstring>
#include <string>
using namespace std;

struct Node {
    char* key;   // Рядок, який зберігає вузол
    Node* prev;  // Попередній вузол
    Node* next;  // Наступний вузол
};

struct List {
    Node* head;
    Node* tail;
};

void addBack(List& list, const char* key) {
    Node* node = new Node;
    node->key = new char[strlen(key) + 1];
    strcpy(node->key, key);

    node->prev = list.tail;
    node->next = nullptr;

    if (list.tail != nullptr) {
        list.tail->next = node;
    } else {
        list.head = node;
    }

    list.tail = node;
}

List createList(int n) {
    List list{nullptr, nullptr};

    for (int i = 0; i < n; i++) {
        string key;
        cout << "Введіть ключ " << i + 1 << ": ";
        cin >> key;
        addBack(list, key.c_str());
    }

    return list;
}

void printList(const List& list) {
    if (list.head == nullptr) {
        cout << "Список порожній.\n";
        return;
    }

    cout << "Список: ";
    for (const Node* node = list.head; node != nullptr; node = node->next) {
        cout << node->key << ' ';
    }
    cout << '\n';
}

bool removeByKey(List& list, const char* key) {
    Node* node = list.head;

    while (node != nullptr && strcmp(node->key, key) != 0) {
        node = node->next;
    }

    if (node == nullptr) {
        return false;
    }

    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }

    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }

    delete[] node->key;
    delete node;
    return true;
}

void destroyList(List& list) {
    while (list.head != nullptr) {
        Node* node = list.head;
        list.head = node->next;

        delete[] node->key;
        delete node;
    }

    list.tail = nullptr;
}

int main() {
    int n;
    cout << "Введіть початкову кількість елементів: ";
    if (!(cin >> n) || n < 0) {
        cout << "Некоректна кількість елементів.\n";
        return 1;
    }

    List list = createList(n);
    printList(list);

    string key;
    cout << "Введіть ключ для видалення: ";
    if (!(cin >> key)) {
        destroyList(list);
        return 1;
    }

    if (removeByKey(list, key.c_str())) {
        printList(list);
    } else {
        cout << "Ключ не знайдено.\n";
    }

    int k;
    cout << "Скільки елементів додати в кінець? ";
    if (!(cin >> k) || k < 0) {
        cout << "Некоректна кількість елементів.\n";
        destroyList(list);
        return 1;
    }

    for (int i = 0; i < k; i++) {
        cout << "Введіть новий ключ " << i + 1 << ": ";
        if (!(cin >> key)) {
            destroyList(list);
            return 1;
        }

        addBack(list, key.c_str());
        printList(list);
    }

    destroyList(list);
    printList(list);

    return 0;
}