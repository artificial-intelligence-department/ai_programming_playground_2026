#include <iostream>
using namespace std;

/*
 * Задача: Лабораторна 10, варіант 6
 * Щербак Орислав
 * Група ШІ-11
 */

struct Node {
    int key;
    Node* next;
    Node* prev;
};

struct DoublyLinkedList {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

Node* makeNode(int value) {
    Node* p = new Node;
    p->key = value;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void pushBack(DoublyLinkedList& list, int value) {
    Node* p = makeNode(value);
    p->prev = list.tail;
    if (list.tail != nullptr) {
        list.tail->next = p;
    } else {
        list.head = p;
    }
    list.tail = p;
    list.size++;
}

void createList(DoublyLinkedList& list, int n) {
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        pushBack(list, value);
    }
}

void pushFront(DoublyLinkedList& list, int value) {
    Node* p = makeNode(value);
    p->next = list.head;
    if (list.head != nullptr) {
        list.head->prev = p;
    } else {
        list.tail = p;
    }
    list.head = p;
    list.size++;
}

Node* getNth(const DoublyLinkedList& list, int number) {
    if (number < 1 || number > list.size) {
        return nullptr;
    }
    Node* p = list.head;
    for (int i = 1; i < number; i++) {
        p = p->next;
    }
    return p;
}

void deleteNth(DoublyLinkedList& list, int number) {
    Node* p = getNth(list, number);
    if (p == nullptr) {
        cout << "Невірний номер елемента!" << endl;
        return;
    }
    if (p->prev != nullptr) {
        p->prev->next = p->next;
    } else {
        list.head = p->next;
    }
    if (p->next != nullptr) {
        p->next->prev = p->prev;
    } else {
        list.tail = p->prev;
    }
    delete p;
    list.size--;
}

void printList(const DoublyLinkedList& list) {
    if (list.head == nullptr) {
        cout << "Список порожній!" << endl;
        return;
    }
    Node* p = list.head;
    while (p != nullptr) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void deleteList(DoublyLinkedList& list) {
    Node* p = list.head;
    while (p != nullptr) {
        Node* next = p->next;
        delete p;
        p = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main() {
    DoublyLinkedList list;
    int n, number, value;
    cout << "Введіть кількість елементів: ";
    cin >> n;
    cout << "Введіть елементи: ";
    createList(list, n);
    cout << "Початковий список: ";
    printList(list);
    cout << "Введіть номер елемента для видалення: ";
    cin >> number;
    deleteNth(list, number);
    cout << "Список після видалення: ";
    printList(list);
    cout << "Введіть значення для додавання: ";
    cin >> value;
    pushFront(list, value);
    cout << "Список після додавання: ";
    printList(list);
    deleteList(list);
    cout << "Список після очищення: ";
    printList(list);
    return 0;
}
