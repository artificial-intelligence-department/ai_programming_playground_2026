/*
 * Задача: Algotester Lab 78v1 (реалізація через шаблон класу)
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
#include <iostream>
#include <cstring>
using namespace std;
//стоврили двонаправлений список через шаблон
template <typename T>
struct Node {
    T value;
    Node<T> *prev;
    Node<T> *next;
};

template <typename T>
class List {
public:
    Node<T> *start;
    Node<T> *end;
    int size;

    List() {
        start = nullptr;
        end = nullptr;
        size = 0;
    }

    ~List() {
        while (start != nullptr) {
            removeNode(start);
        }
    }

    Node<T> *getNode(int index) const {
        Node<T> *p = start;
        int i = 0;
        while (i < index) {
            p = p->next;
            i++;
        }
        return p;
    }

    // вставити число 
    void insertAt(int index, T value) {
        Node<T> *n = new Node<T>;
        n->value = value;

        Node<T> *right = nullptr;
        Node<T> *left = nullptr;
        if (index < size) {
            right = getNode(index);
            left = right->prev;
        } else {
            right = nullptr;
            left = end;
        }

        n->prev = left;
        n->next = right;

        if (left != nullptr) left->next = n;
        else                 start = n;

        if (right != nullptr) right->prev = n;
        else                  end = n;

        size++;
    }

    // видалити
    void removeNode(Node<T> *p) {
        Node<T> *left  = p->prev;
        Node<T> *right = p->next;

        if (left != nullptr)
            left->next = right;
        else
            start = right;

        if (right != nullptr)
            right->prev = left;
        else
            end = left;

        delete p;
        size--;
    }
};

// друк
template <typename T>
ostream &operator<<(ostream &os, const List<T> &train) {
    Node<T> *p = train.start;
    while (p != nullptr) {
        os << p->value << " ";
        p = p->next;
    }
    return os;
}

int main() {
    List<int> train;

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
                train.insertAt(index + i, x);
            }
        }
        else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            for (int i = 0; i < n; i++)
                train.removeNode(train.getNode(index));
        }
        else if (strcmp(cmd, "size") == 0) {
            cout << train.size << endl;
        }
        else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << train.getNode(index)->value << endl;
        }
        else if (strcmp(cmd, "set") == 0) {
            int index, x;
            cin >> index >> x;
            train.getNode(index)->value = x;
        }
        else if (strcmp(cmd, "print") == 0) {
            cout << train << endl;
        }
    }

    return 0;
}