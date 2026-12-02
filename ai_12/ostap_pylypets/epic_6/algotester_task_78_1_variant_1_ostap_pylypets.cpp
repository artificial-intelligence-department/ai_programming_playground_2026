/*Algotester 78 v1
Остап Пилииець ШІ-12*/

#include <cstring>
#include <iostream>

using namespace std;

struct Node {
    int value;
    Node *next;
    Node *prev;
};

struct List {
    Node *head = nullptr;
    Node *tail = nullptr;
    int length = 0;
};

Node *getNode(const List &list, int index) {
    if (index == list.length) {
        return nullptr;
    }

    Node *node = list.head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }
    return node;
}

void functInsert(List &list, int index, int n) {
    Node *right = getNode(list, index);
    Node *left = list.tail;

    if (right != nullptr) {
        left = right->prev;
    }

    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        Node *node = new Node{value, right, left};

        if (left != nullptr) {
            left->next = node;
        } else {
            list.head = node;
        }

        if (right != nullptr) {
            right->prev = node;
        } else {
            list.tail = node;
        }

        left = node;
        list.length++;
    }
}

void functErase(List &list, int index, int n) {
    if (n == 0) {
        return;
    }

    Node *current = getNode(list, index);
    Node *left = current->prev;

    for (int i = 0; i < n; i++) {
        Node *next = current->next;
        delete current;
        current = next;
    }

    
    if (left != nullptr) {
        left->next = current;
    } else {
        list.head = current;
    }

    if (current != nullptr) {
        current->prev = left;
    } else {
        list.tail = left;
    }

    list.length -= n;
}

ostream &operator<<(ostream &out, const List &list) {
    for (const Node *node = list.head; node != nullptr; node = node->next) {
        if (node != list.head) {
            out << ' ';
        }
        out << node->value;
    }
    return out;
}

int main() {
    List list;
    int Q;
    cin >> Q;

    for (int i = 0; i < Q; i++) {
        char input[7];
        cin.width(sizeof input);
        cin >> input;

        if (strcmp(input, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            functInsert(list, index, n);
        } else if (strcmp(input, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            functErase(list, index, n);
        } else if (strcmp(input, "size") == 0) {
            cout << list.length << '\n';
        } else if (strcmp(input, "get") == 0) {
            int index;
            cin >> index;
            cout << getNode(list, index)->value << '\n';
        } else if (strcmp(input, "set") == 0) {
            int index, value;
            cin >> index >> value;
            getNode(list, index)->value = value;
        } else if (strcmp(input, "print") == 0) {
            cout << list << '\n';
        }
    }

    functErase(list, 0, list.length);
    return 0;
}