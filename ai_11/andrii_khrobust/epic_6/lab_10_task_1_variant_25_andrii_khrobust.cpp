#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    char* key;
    Node* next;
    Node* prev;
};

struct DblLinkedList {
    int size;
    Node* head;
    Node* tail;
};

Node* createNode(const char* value) {
    Node* node = new Node;
    node->key = new char[strlen(value) + 1];
    strcpy(node->key, value);
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

DblLinkedList* createList() {
    DblLinkedList* list = new DblLinkedList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}

void pushBack(DblLinkedList* list, const char* value) {
    Node* node = createNode(value);
    node->prev = list->tail;
    if (list->tail != nullptr) {
        list->tail->next = node;
    }
    else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
}

void printList(DblLinkedList* list) {
    if (list->head == nullptr) {
        cout << "Список порожній!" << endl;
        return;
    }
    Node* p = list->head;
    while (p != nullptr) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

Node* getNth(DblLinkedList* list, int index) {
    Node* p = list->head;
    int i = 0;
    while (p != nullptr && i < index) {
        p = p->next;
        i++;
    }
    return p;
}

bool deleteByKey(DblLinkedList* list, const char* value) {
    Node* p = list->head;
    while (p != nullptr && strcmp(p->key, value) != 0) {
        p = p->next;
    }
    if (p == nullptr) {
        return false;
    }
    if (p->prev != nullptr) {
        p->prev->next = p->next;
    }
    else {
        list->head = p->next;
    }
    if (p->next != nullptr) {
        p->next->prev = p->prev;
    }
    else {
        list->tail = p->prev;
    }
    delete[] p->key;
    delete p;
    list->size--;
    return true;
}

bool insertKBefore(DblLinkedList* list, int number, int k) {
    if (number < 1 || number > list->size || k < 0) {
        return false;
    }
    Node* target = getNth(list, number - 1);
    char value[256];
    for (int i = 0; i < k; i++) {
        cout << "Введіть елемент " << i + 1 << ": ";
        cin.getline(value, 256);
        Node* node = createNode(value);
        node->next = target;
        node->prev = target->prev;
        if (target->prev != nullptr) {
            target->prev->next = node;
        }
        else {
            list->head = node;
        }
        target->prev = node;
        list->size++;
    }
    return true;
}

int main() {
    DblLinkedList* list = createList();
    int n;
    char value[256];
    cout << "Введіть кількість початкових елементів: ";
    cin >> n;
    cin.ignore(256, '\n');
    for (int i = 0; i < n; i++) {
        cout << "Введіть елемент " << i + 1 << ": ";
        cin.getline(value, 256);
        pushBack(list, value);
    }
    cout <<endl<< "Початковий список: ";
    printList(list);
    cout <<endl<< "Введіть елемент для видалення: ";
    cin.getline(value, 256);
    if (deleteByKey(list, value)) {
        cout << "Елемент видалено." << endl;
    }
    else {
        cout << "Елемент не знайдено." << endl;
    }
    cout << "Список після видалення: ";
    printList(list);
    int number, k;
    cout << "\nВведіть номер елемента, перед яким потрібно додати нові елементи: ";
    cin >> number;
    cout << "Введіть кількість нових елементів: ";
    cin >> k;
    cin.ignore(256, '\n');
    if (insertKBefore(list, number, k)) {
        cout << "Елементи додано." << endl;
    }
    else {
        cout << "Некоректний номер або кількість елементів." << endl;
    }
    cout << "Список після додавання: ";
    printList(list);
    Node* p = list->head;
    while (p != nullptr) {
    Node* next = p->next;
    delete[] p->key;
    delete p;
    p = next;
    }
    delete list;
    return 0;
}