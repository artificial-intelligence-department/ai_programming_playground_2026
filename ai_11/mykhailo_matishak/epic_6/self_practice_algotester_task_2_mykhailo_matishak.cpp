/*Self Practice Work. Задача: Сусідні послідовні (Algotester 1856)
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int value;
    int pos;
    bool removed;
    Node *prev;
    Node *next;
};

bool byValue(Node *a, Node *b) {
    if (a->value != b->value) {
        return a->value < b->value;
    }
    return a->pos < b->pos;
}

void removeNode(Node *p) {
    if (p->prev != nullptr) {
        p->prev->next = p->next;
    }
    if (p->next != nullptr) {
        p->next->prev = p->prev;
    }
    p->removed = true;
}

int main() {
    int n;
    cin >> n;

    Node *nodes = new Node[n];
    Node **order = new Node *[n];

    for (int i = 0; i < n; i++) {
        cin >> nodes[i].value;
        nodes[i].pos = i;
        nodes[i].removed = false;
        nodes[i].prev = nullptr;
        nodes[i].next = nullptr;
        if (i > 0) {
            nodes[i].prev = &nodes[i - 1];
            nodes[i - 1].next = &nodes[i];
        }
        order[i] = &nodes[i];
    }

    sort(order, order + n, byValue);

    int left = n;
    bool ok = true;

    for (int k = 0; k < n && left > 1; k++) {
        Node *p = order[k];
        if (p->removed) {
            continue;
        }

        int v = p->value;

        Node *first = p;
        while (first->prev != nullptr && first->prev->value == v) {
            first = first->prev;
        }
        Node *last = p;
        while (last->next != nullptr && last->next->value == v) {
            last = last->next;
        }

        bool canRemove = false;
        if (first->prev != nullptr && first->prev->value == v + 1) {
            canRemove = true;
        }
        if (last->next != nullptr && last->next->value == v + 1) {
            canRemove = true;
        }

        if (!canRemove) {
            ok = false;
            break;
        }

        Node *stop = last->next;
        Node *cur = first;
        while (cur != stop && left > 1) {
            Node *next = cur->next;
            removeNode(cur);
            left--;
            cur = next;
        }
    }

    if (ok && left == 1) {
        cout << "TAK\n";
    } else {
        cout << "NI\n";
    }

    delete[] nodes;
    delete[] order;
    return 0;
}
