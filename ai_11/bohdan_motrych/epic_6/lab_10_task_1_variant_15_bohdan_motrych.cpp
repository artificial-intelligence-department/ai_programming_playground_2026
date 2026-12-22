#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    char* pc;
    Node* next;
    Node* prev;
};

struct DblLinkedList {
    int size;
    Node* head;
    Node* tail;
};

DblLinkedList* createList() {
    DblLinkedList* list = new DblLinkedList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}

void pushBack(DblLinkedList* list, const char* data) {
    Node* tmp = new Node;

    tmp->pc = new char[strlen(data) + 1];
    strcpy(tmp->pc, data);

    tmp->next = nullptr;
    tmp->prev = list->tail;

    if (list->tail != nullptr)
        list->tail->next = tmp;
    else
        list->head = tmp;

    list->tail = tmp;
    list->size++;
}

void printList(DblLinkedList* list) {
    if (list->head == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }

    Node* p = list->head;

    while (p != nullptr) {
        cout << p->pc << " ";
        p = p->next;
    }

    cout << endl;
}

void deleteKFromEnd(DblLinkedList* list, int k) {
    if (k < 0 || k > list->size) {
        cout << "Incorrect K!" << endl;
        return;
    }

    for (int i = 0; i < k; i++) {
        Node* tmp = list->tail;

        list->tail = tmp->prev;

        if (list->tail != nullptr)
            list->tail->next = nullptr;
        else
            list->head = nullptr;

        delete[] tmp->pc;
        delete tmp;

        list->size--;
    }
}

void insertAfterKey(DblLinkedList* list,
                    const char* key,
                    const char* value) {

    Node* p = list->head;

    while (p != nullptr &&
           strcmp(p->pc, key) != 0) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Key not found!" << endl;
        return;
    }

    Node* tmp = new Node;

    tmp->pc = new char[strlen(value) + 1];
    strcpy(tmp->pc, value);

    tmp->prev = p;
    tmp->next = p->next;

    if (p->next != nullptr)
        p->next->prev = tmp;
    else
        list->tail = tmp;

    p->next = tmp;
    list->size++;
}

void deleteList(DblLinkedList* list) {
    Node* p = list->head;

    while (p != nullptr) {
        Node* tmp = p;
        p = p->next;

        delete[] tmp->pc;
        delete tmp;
    }

    delete list;
}

int main() {
    DblLinkedList* list = createList();

    pushBack(list, "Apple");
    pushBack(list, "Banana");
    pushBack(list, "Cherry");
    pushBack(list, "Orange");
    pushBack(list, "Kiwi");

    cout << "Initial list: ";
    printList(list);

    int k;

    cout << "Enter K: ";
    cin >> k;

    deleteKFromEnd(list, k);

    cout << "List after deleting K elements: ";
    printList(list);

    char key[100];
    char value[100];

    cout << "Enter key: ";
    cin >> key;

    cout << "Enter new element: ";
    cin >> value;

    insertAfterKey(list, key, value);

    cout << "List after insertion: ";
    printList(list);

    deleteList(list);

    return 0;
}