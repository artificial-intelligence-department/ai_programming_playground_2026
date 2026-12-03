#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class Node {
public:
    T val;
    Node<T> *prev;
    Node<T> *next;

    Node(T v, Node<T> *p = nullptr, Node<T> *n = nullptr) {
        val = v;
        prev = p;
        next = n;
    }
};

template <typename T>
class DList {
private:
    Node<T> *head;
    int count;

public:
    DList() {
        head = nullptr;
        count = 0;
    }

    Node<T>* nodeAt(int i) {
        Node<T> *p = head;
        for (int k = 0; k < i; k++) {
            p = p->next;
        }
        return p;
    }

    Node<T>* insertAfter(Node<T> *q, T x) {
        Node<T> *p = new Node<T>(x, q, nullptr);
        if (q == nullptr) {
            p->next = head;
            if (head != nullptr) {
                head->prev = p;
            }
            head = p;
        } else {
            p->next = q->next;
            if (q->next != nullptr) {
                q->next->prev = p;
            }
            q->next = p;
        }
        count++;
        return p;
    }

    void removeNode(Node<T> *p) {
        if (p->prev != nullptr) {
            p->prev->next = p->next;
        } else {
            head = p->next;
        }
        if (p->next != nullptr) {
            p->next->prev = p->prev;
        }
        delete p;
        count--;
    }

    int size() {
        return count;
    }

    void clear() {
        while (head != nullptr) {
            Node<T> *t = head;
            head = head->next;
            delete t;
        }
        count = 0;
    }

    Node<T>* getHead() const {
        return head;
    }
};

template <typename T>
ostream& operator<<(ostream &os, const DList<T> &l) {
    for (Node<T> *p = l.getHead(); p != nullptr; p = p->next) {
        os << p->val;
        if (p->next != nullptr) {
            os << " ";
        }
    }
    return os;
}

int main() {
    int q;
    cin >> q;
    DList<int> list;
    char cmd[16];

    for (int i = 0; i < q; i++) {
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            Node<int> *prev = nullptr;
            if (index > 0) {
                prev = list.nodeAt(index - 1);
            }
            for (int k = 0; k < n; k++) {
                int x;
                cin >> x;
                prev = list.insertAfter(prev, x);
            }
        }
        else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            Node<int> *p = list.nodeAt(index);
            for (int k = 0; k < n; k++) {
                Node<int> *next = p->next;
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