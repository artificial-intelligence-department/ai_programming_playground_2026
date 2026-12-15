#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

struct Order {
    char name[21];
    int qty;
};

struct Node {
    Order order;
    Node* next;
};

struct List {
    Node* head;
    Node* tail;
};

void append (List& list, const char* name, int qty) {
    Node* node = new Node();
    strcpy(node->order.name, name);
    node->order.qty = qty;
    node->next = nullptr;


    if (list.head == nullptr) {
        list.head = node;
        list.tail = node;
    }
    else {
        list.tail->next = node;
        list.tail = node;
    }
}

void dequeue (List& list) {
    if (!list.head) return;
    Node* temp = list.head;
    list.head = list.head->next;
    delete temp;
}


int main() {
    int n;
    cin >> n;

    List list;
    list.head = nullptr;
    list.tail = nullptr;

    for (int i = 0; i < n; i++) {
        char action[6];
        cin >> action;
        if (strcmp(action, "ADD") == 0) {
            char name[1000];
            int qty;
            cin >> name;
            cin >> qty;
            append(list, name, qty);
        }
        else if (strcmp(action, "DONE") == 0) {
            dequeue(list);
        }
        else if (strcmp(action, "PRINT") == 0) {
            if (list.head == nullptr) return 0;
            Node* p = list.head;
            do {
                p = 

            } while (p->n)
        }

    }

    while ()


}