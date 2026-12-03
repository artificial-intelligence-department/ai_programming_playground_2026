#include <iostream>
#include <string>
using namespace std;

struct Node {
    int key;
    Node* next;
    Node* prev;
};

struct List {
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;
};

Node* findCur(List* list, int index) {
    Node* node = list->head;

    while (node != nullptr && index > 0) {
        node = node->next;
        --index;
    }

    return node;
}

void insert(List* list) {
    int index, N;
    cin >> index >> N;

    if (index < 0 || index > list->count) {
        for (int i = 0; i < N; ++i) {
            int key;
            cin >> key;
        }
        return;
    }

    Node* node = findCur(list, index);
    Node* previous = list->tail;

    if (node != nullptr) {
        previous = node->prev;
    }

    for (int i = 0; i < N; ++i) {
        int key;
        cin >> key;

        Node* newNode = new Node{key, node, previous};

        if (previous != nullptr) {
            previous->next = newNode;
        } else {
            list->head = newNode;
        }

        if (node != nullptr) {
            node->prev = newNode;
        } else {
            list->tail = newNode;
        }

        previous = newNode;
        ++list->count;
    }
}

void erase(List* list) {
    int index, N;
    cin >> index >> N;

    if (index < 0 || index >= list->count ||
        N <= 0 || N > list->count - index) {
        return;
    }

    Node* node = findCur(list, index);
    Node* previous = node->prev;

    for (int i = 0; i < N; ++i) {
        Node* next = node->next;
        delete node;
        node = next;
    }

    if (previous != nullptr) {
        previous->next = node;
    } else {
        list->head = node;
    }

    if (node != nullptr) {
        node->prev = previous;
    } else {
        list->tail = previous;
    }

    list->count -= N;
}

void get(List* list) {
    int index;
    cin >> index;

    if (index < 0 || index >= list->count) {
        cout << "Error" << endl;
        return;
    }

    Node* node = findCur(list, index);
    cout << node->key << endl;
}

void set(List* list) {
    int index, key;
    cin >> index >> key;

    if (index < 0 || index >= list->count) {
        return;
    }

    Node* node = findCur(list, index);
    node->key = key;
}

void printList(List* list) {
    Node* node = list->head;

    while (node != nullptr) {
        cout << node->key << " ";
        node = node->next;
    }

    cout << endl;
}

int main() {
    List list;
    int q;
    cin >> q;

    for (int i = 0; i < q; ++i) {
        string command;
        cin >> command;

        if (command == "insert") {
            insert(&list);
        }
        else if (command == "erase") {
            erase(&list);
        }
        else if (command == "size") {
            cout << list.count << endl;
        }
        else if (command == "get") {
            get(&list);
        }
        else if (command == "set") {
            set(&list);
        }
        else if (command == "print") {
            printList(&list);
        }
    }

    while (list.head != nullptr) {
        Node* next = list.head->next;
        delete list.head;
        list.head = next;
    }

    return 0;
}