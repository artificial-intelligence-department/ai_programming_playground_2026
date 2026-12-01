#include <iostream>
#include <cstring>
#include <string>

using namespace std;

struct Node {
    char* key;
    Node* next;
    Node* prev;
};

// Створення нового елемента
Node* createNode(string value) {
    Node* p = new Node;

    p->key = new char[value.length() + 1];
    strcpy(p->key, value.c_str());

    p->next = NULL;
    p->prev = NULL;

    return p;
}

// Створення двонаправленого списку
Node* createList(int n) {
    Node* head = NULL;
    Node* tail = NULL;

    for (int i = 0; i < n; i++) {
        string value;

        cout << "Enter string: ";
        cin >> value;

        Node* p = createNode(value);

        if (head == NULL) {
            head = p;
            tail = p;
        }
        else {
            tail->next = p;
            p->prev = tail;
            tail = p;
        }
    }

    return head;
}

// Друк списку
void printList(Node* head) {
    if (head == NULL) {
        cout << "List is empty!" << endl;
        return;
    }

    Node* p = head;

    cout << "List: ";

    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }

    cout << endl;
}

// Видалення елемента із заданим ключем
Node* deleteByKey(Node* head, string key) {
    Node* p = head;

    while (p != NULL && strcmp(p->key, key.c_str()) != 0) {
        p = p->next;
    }

    if (p == NULL) {
        cout << "Element not found!" << endl;
        return head;
    }

    if (p == head) {
        head = p->next;

        if (head != NULL) {
            head->prev = NULL;
        }
    }
    else {
        p->prev->next = p->next;

        if (p->next != NULL) {
            p->next->prev = p->prev;
        }
    }

    delete[] p->key;
    delete p;

    cout << "Element deleted!" << endl;

    return head;
}

// Додавання K елементів на початок списку
Node* addKToBeginning(Node* head, int k) {
    for (int i = 0; i < k; i++) {
        string value;

        cout << "Enter string: ";
        cin >> value;

        Node* p = createNode(value);

        p->next = head;

        if (head != NULL) {
            head->prev = p;
        }

        head = p;
    }

    return head;
}

// Знищення всього списку
void destroyList(Node*& head) {
    Node* p = head;

    while (p != NULL) {
        Node* nextNode = p->next;

        delete[] p->key;
        delete p;

        p = nextNode;
    }

    head = NULL;
}

int main() {
    Node* head = NULL;

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    head = createList(n);
    printList(head);

    string key;

    cout << "\nEnter key to delete: ";
    cin >> key;

    head = deleteByKey(head, key);
    printList(head);

    int k;

    cout << "\nEnter K: ";
    cin >> k;

    head = addKToBeginning(head, k);
    printList(head);

    destroyList(head);

    cout << "\nList destroyed!" << endl;

    return 0;
}