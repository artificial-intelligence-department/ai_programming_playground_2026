#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};

struct List {
    Node* head;
    Node* tail;
};

// Створення порожнього списку
List createList() {
    return {nullptr, nullptr};
}

Node* createNode(const char* key) {
    Node* node = new Node{new char[strlen(key) + 1], nullptr, nullptr};
    strcpy(node->key, key);
    return node;
}

void addFront(List& list, const char* key) {
    Node* node = createNode(key);
    node->next = list.head;

    if (list.head) list.head->prev = node;
    else list.tail = node;

    list.head = node;
}

void addBack(List& list, const char* key) {
    Node* node = createNode(key);
    node->prev = list.tail;

    if (list.tail) list.tail->next = node;
    else list.head = node;

    list.tail = node;
}

// Знищення першого елемента із заданим ключем
bool removeByKey(List& list, const char* key) {
    Node* cur = list.head;
    while (cur && strcmp(cur->key, key) != 0) cur = cur->next;

    if (!cur) return false;

    if (cur->prev) cur->prev->next = cur->next;
    else list.head = cur->next;

    if (cur->next) cur->next->prev = cur->prev;
    else list.tail = cur->prev;

    delete[] cur->key;
    delete cur;
    return true;
}

void printList(const List& list) {
    if (!list.head) {
        cout << "Список порожній\n";
        return;
    }
    for (Node* cur = list.head; cur; cur = cur->next) {
        cout << cur->key << ' ';
    }
    cout << '\n';
}

void destroyList(List& list) {
    while (list.head) {
        Node* next = list.head->next;
        delete[] list.head->key;
        delete list.head;
        list.head = next;
    }
    list.tail = nullptr;
}

void readKey(char* key) {
    cin.width(100);
    cin >> key;
}

int main() {
    List list = createList();
    char key[100] = "";
    int n = 0, k = 0;

    cout << "Кількість елементів: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Ключ: ";
        readKey(key);
        addBack(list, key);
    }
    printList(list);

    cout << "Ключ для видалення: ";
    readKey(key);
    if (!removeByKey(list, key)) cout << "Елемент не знайдено\n";
    printList(list);

    cout << "K = ";
    cin >> k;
    for (int i = 0; i < k; i++) {
        cout << "Ключ: ";
        readKey(key);
        addFront(list, key);
    }
    printList(list);

    destroyList(list);
    printList(list);

    return 0;
}