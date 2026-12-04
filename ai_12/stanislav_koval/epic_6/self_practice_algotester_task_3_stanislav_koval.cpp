//Максимальне щастя
#include <iostream>
using namespace std;

struct Node {
    int current;
    Node* next;
    Node* prev;
};

struct List {
    Node* head = nullptr;
    Node* tail = nullptr;
};

void createList(List* list, int n) {
    for (int i = 0; i < n; ++i) {
        int key;
        cin >> key;

        if (list->head == nullptr) {
            Node* newNode = new Node{key, nullptr, nullptr};
            list->head = newNode;
            list->tail = newNode;
        } else {
            Node* newNode = new Node{key, nullptr, list->tail};
            list->tail->next = newNode;
            list->tail = newNode;
        }
    }
}

void erase(Node* node, int& count) {
    Node* left = node->prev;
    Node* right = node->next;

    if (left->current == 7 && right->current == 7) {
        count += 14;
    } else if (left->current == 7 || right->current == 7) {
        count += 11;
    } else {
        count += 8;
    }

    left->next = right;
    right->prev = left;
    delete node;
}

int main() {
    int n;
    cin >> n;

    List list;
    createList(&list, n);
    int count = 0;

    for (Node* node = list.head; node != nullptr; node = node->next) {
        if (node->current != 7) {
            continue;
        }

        for (Node* left = node->prev;
            left != nullptr && left != list.head && left->current == 4;
            left = node->prev) {
            erase(left, count);
        }

        for (Node* right = node->next;
            right != nullptr && right != list.tail && right->current == 4;
            right = node->next) {
            erase(right, count);
        }
    }

    Node* next = nullptr;
    for (Node* node = list.head->next; node != list.tail; node = next) {
        next = node->next;

        if (node->prev->current == 7 && next->current == 7) {
            erase(node, count);
        }
    }


    for (Node* node = list.head->next;
        node != list.tail;
        node = list.head->next) {
        erase(node, count);
    }

    cout << count << '\n';

    delete list.head;
    delete list.tail;
    return 0;
}