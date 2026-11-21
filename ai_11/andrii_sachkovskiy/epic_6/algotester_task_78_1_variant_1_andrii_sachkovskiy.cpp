/*
 * Задача: Algotester Lab 78v1 (реалізація через структуру)
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
//суть завдання зробити різні дії з двох направленим списком
#include <iostream>
#include <cstring> 
using namespace std;


struct Node {
    int value;
    Node *prev; 
    Node *next;
};

struct List {
    Node *start; 
    Node *end;
    int size; 
  };


// створити порожній список
void createList(List &train) {
    train.start = nullptr;
    train.end = nullptr;
    train.size = 0;
}

// дати вагон за номером
Node *getNode(const List &train, int index) {
    Node *p = train.start;
    int i = 0;
    while (i < index) {
        p = p->next;
        i++;
    }
    return p;
}

// вставити число value на місце index
void insertAt(List &train, int index, int value) {
    Node *n = new Node;
    n->value = value;

    Node *right = nullptr;
    Node *left = nullptr;
    if (index < train.size) {
        right = getNode(train, index);
        left = right->prev;
    } else {
        right = nullptr;
        left = train.end;
    }

    n->prev = left;
    n->next = right;

    if (left != nullptr) left->next = n;
    else                 train.start = n;

    if (right != nullptr) right->prev = n;
    else                  train.end = n;

    train.size++;
}

// видалити один вагон 
void removeNode(List &train, Node *p) {
    Node *left  = p->prev;
    Node *right = p->next;

    if (left != nullptr)
        left->next = right;
    else
        train.start = right;

    if (right != nullptr)
        right->prev = left;
    else
        train.end = left;

    delete p;
    train.size--;
}

// друк списку
ostream &operator<<(ostream &os, const List &train) {
    Node *p = train.start;
    while (p != nullptr) {
        os << p->value << " ";
        p = p->next;
    }
    return os;
}

// знищити список
void destroyList(List &train) {
    while (train.start != nullptr) {
        removeNode(train, train.start);
    }
}

int main() {
    List train;
    createList(train);

    int q;
    cin >> q;

    char cmd[10];
    for (int k = 0; k < q; k++) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            for (int i = 0; i < n; i++) {
                int x;
                cin >> x;
                insertAt(train, index + i, x);
            }
        }
        else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            for (int i = 0; i < n; i++)
                removeNode(train, getNode(train, index));
        }
        else if (strcmp(cmd, "size") == 0) {
            cout << train.size << endl;
        }
        else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << getNode(train, index)->value << endl;
        }
        else if (strcmp(cmd, "set") == 0) {
            int index, x;
            cin >> index >> x;
            getNode(train, index)->value = x;
        }
        else if (strcmp(cmd, "print") == 0) {
            cout << train << endl;
        }
    }

    destroyList(train);
    return 0;
}