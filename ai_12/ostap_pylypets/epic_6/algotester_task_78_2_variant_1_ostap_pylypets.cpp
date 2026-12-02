/*Algotester 78
Остап Пилииець ШІ-12*/

#include <iostream>

using namespace std;

template <typename T>
class List {
private:
    class Node {
    public:
        T value;
        Node *next;
        Node *prev;
    };
    Node *head = nullptr;
    Node *tail = nullptr;
    int length = 0;

    static Node *createNode(const T &value) {
        return new Node{value, nullptr, nullptr};
    }

    Node *findNode(int index) const {
        if (index < length / 2) {
            Node *current = head;

            for (int i = 0; i < index; i++) {
                current = current->next;
            }

            return current;
        }

        Node *current = tail;

        for (int i = length - 1; i > index; i--) {
            current = current->prev;
        }

        return current;
    }

public:
    void insert() {
        int index, count;
        cin >> index >> count;

        if (count == 0) return;

        Node *right = nullptr;
        Node *left = tail;

        if (index < length) {
            right = findNode(index);
            left = right->prev;
        }

        for (int i = 0; i < count; i++) {
            T value;
            cin >> value;

            Node *added = createNode(value);
            added->prev = left;
            added->next = right;

            if (left != nullptr) left->next = added;
            else head = added;

            if (right != nullptr) right->prev = added;
            else tail = added;

            left = added;
        }

        length += count;
    }

    void erase(int index, int count) {
        if (count == 0) return;

        Node *current = findNode(index);
        Node *left = current->prev;

        for (int i = 0; i < count; i++) {
            Node *next = current->next;
            delete current;
            current = next;
        }

        if (left != nullptr) left->next = current;
        else head = current;

        if (current != nullptr) current->prev = left;
        else tail = left;

        length -= count;
    }

    int size() const {
        return length;
    }

    void get() const {
        int index;
        cin >> index;
        cout << findNode(index)->value << '\n';
    }

    void set() {
        int index;
        T value;
        cin >> index >> value;
        findNode(index)->value = value;
    }

    void print() const {
        cout << *this << '\n';
    }

    friend ostream &operator<<(ostream &out, const List &list) {
        const Node *current = list.head;

        while (current != nullptr) {
            out << current->value;
            if (current->next != nullptr) out << ' ';
            current = current->next;
        }

        return out;
    }
};

int main() {
    List<int> numbers;
    int queryCount;

    if (!(cin >> queryCount)) return 0;

    for (int i = 0; i < queryCount; i++) {
        char command[10];
        cin.width(sizeof(command));
        if (!(cin >> command)) break;

        if (command[0] == 'i') {
            numbers.insert();
        } else if (command[0] == 'e') {
            int index, count;
            cin >> index >> count;
            numbers.erase(index, count);
        } else if (command[0] == 'g') {
            numbers.get();
        } else if (command[0] == 'p') {
            numbers.print();
        } else if (command[0] == 's') {
            if (command[1] == 'i') cout << numbers.size() << '\n';
            else numbers.set();
        }
    }

    numbers.erase(0, numbers.size());
    return 0;
}