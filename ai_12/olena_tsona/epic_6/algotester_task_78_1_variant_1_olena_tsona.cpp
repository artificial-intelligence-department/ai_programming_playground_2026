#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    int val;
    Node *prev;
    Node *next;
};

struct DList {
    Node *head = nullptr;
    Node *tail = nullptr;
    int count = 0;

    Node* nodeAt(int i) {
        Node *p = head;
        for (int k = 0; k < i; k++) {
            p = p->next;
        }
        return p;
    }

    Node* insertAfter(Node *q, int x) {
        Node *p = new Node{x, q, nullptr};
        if (q == nullptr) {
            p->next = head;
            if (head) {
                head->prev = p;
            } else {
                tail = p;
            }
            head = p;
        } else {
            p->next = q->next;
            if (q->next) {
                q->next->prev = p;
            } else {
                tail = p;
            }
            q->next = p;
        }
        count++;
        return p;
    }

    void removeNode(Node *p) {
        if (p->prev)
            p->prev->next = p->next;
        else
            head = p->next;

        if (p->next)
            p->next->prev = p->prev;
        else
            tail = p->prev;

        delete p;
        count--;
    }

    int size() {
        return count;
    }

    void clear() {
        while (head != nullptr) {
            Node *t = head;
            head = head->next;
            delete t;
        }
        tail = nullptr;
        count = 0;
    }
};

ostream& operator<<(ostream &os, const DList &l) {
    for (Node *p = l.head; p != nullptr; p = p->next) {
        os << p->val;
        if (p->next) os << " ";
    }
    return os;
}

int main() {
    int q;
    cin >> q;
    DList list;
    char cmd[16];

    for (int i = 0; i < q; i++) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            Node *prev = nullptr;
            if (index > 0) prev = list.nodeAt(index - 1);
            for (int k = 0; k < n; k++) {
                int x;
                cin >> x;
                prev = list.insertAfter(prev, x);
            }
        }
        else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            Node *p = list.nodeAt(index);
            for (int k = 0; k < n; k++) {
                Node *next = p->next;
                list.removeNode(p);
                p = next;
            }
        }
        else if (strcmp(cmd, "size") == 0) {
            cout << list.size() << endl;
        }
        else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << list.nodeAt(index)->val << endl;
        }
        else if (strcmp(cmd, "set") == 0) {
            int index, v;
            cin >> index >> v;
            list.nodeAt(index)->val = v;
        }
        else if (strcmp(cmd, "print") == 0) {
            cout << list << endl;
        }
    }

    list.clear();
    return 0;
}