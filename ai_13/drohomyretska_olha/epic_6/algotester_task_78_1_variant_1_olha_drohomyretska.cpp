#include <iostream>
using namespace std;

template <typename T>
struct Node {
    T value;
    Node* prev;
    Node* next;
};

template <typename T>
struct List {
    Node<T>* head = nullptr;
    Node<T>* tail = nullptr;
    int size = 0;
};

template <typename T>
Node<T>* nodeAt(const List<T>& list, int index) {
    if (index == list.size) return nullptr;

    // Шукаємо від ближчого кінця списку.
    if (index < list.size / 2) {
        Node<T>* p = list.head;
        for (int i = 0; i < index; ++i)
            p = p->next;
        return p;
    }

    Node<T>* p = list.tail;
    for (int i = list.size - 1; i > index; --i)
        p = p->prev;
    return p;
}

template <typename T>
void insert(List<T>& list, int index, int n, const T* values) {
    if (n == 0) return;

    Node<T>* right = nodeAt(list, index);
    Node<T>* left = right ? right->prev : list.tail;

    // Вставляємо перед right, зберігаючи порядок значень.
    for (int i = 0; i < n; ++i) {
        Node<T>* p = new Node<T>{values[i], left, right};

        if (left) left->next = p;
        else list.head = p;

        left = p;
    }

    if (right) right->prev = left;
    else list.tail = left;

    list.size += n;
}

template <typename T>
void erase(List<T>& list, int index, int n) {
    if (n == 0) return;

    Node<T>* p = nodeAt(list, index);
    Node<T>* left = p->prev;

    for (int i = 0; i < n; ++i) {
        Node<T>* next = p->next;
        delete p;
        p = next;
    }

    // Відновлюємо зв'язки навколо видаленої ділянки.
    if (left) left->next = p;
    else list.head = p;

    if (p) p->prev = left;
    else list.tail = left;

    list.size -= n;
}

template <typename T>
ostream& operator<<(ostream& out, const List<T>& list) {
    for (Node<T>* p = list.head; p; p = p->next) {
        if (p != list.head) out << ' ';
        out << p->value;
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    List<int> list;
    int q;
    cin >> q;

    while (q--) {
        char command[7];
        cin >> command;

        if (command[0] == 'i') {
            int index, n;
            cin >> index >> n;

            int* values = new int[n];
            for (int i = 0; i < n; ++i)
                cin >> values[i];

            insert(list, index, n, values);
            delete[] values;
        } else if (command[0] == 'e') {
            int index, n;
            cin >> index >> n;
            erase(list, index, n);
        } else if (command[0] == 's' && command[1] == 'i') {
            cout << list.size << '\n';
        } else if (command[0] == 'g') {
            int index;
            cin >> index;
            cout << nodeAt(list, index)->value << '\n';
        } else if (command[0] == 's') {
            int index, value;
            cin >> index >> value;
            nodeAt(list, index)->value = value;
        } else if (command[0] == 'p') {
            cout << list << '\n';
        }
    }

    // Звільняємо пам'ять усіх вузлів.
    erase(list, 0, list.size);
    return 0;
}