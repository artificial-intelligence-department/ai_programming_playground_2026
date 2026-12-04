#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class List {
private:
    class Node {
    public:
        T key;
        Node* next;
        Node* prev;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

    Node* findCur(int index) const {
        Node* node = head;

        for (int i = 0; node != nullptr && i < index; ++i) {
            node = node->next;
        }

        return node;
    }

public:
    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    ~List() {
        for (Node* node = head; node != nullptr; node = head) {
            head = node->next;
            delete node;
        }
    }

    void insert() {
        int index, n;
        cin >> index >> n;

        if (index < 0 || index > count) {
            for (int i = 0; i < n; ++i) {
                T key;
                cin >> key;
            }
            return;
        }

        Node* node = findCur(index);
        Node* previous = tail;

        if (node != nullptr) {
            previous = node->prev;
        }

        for (int i = 0; i < n; ++i) {
            T key;
            cin >> key;

            Node* newNode = new Node{key, node, previous};

            if (previous != nullptr) {
                previous->next = newNode;
            } else {
                head = newNode;
            }

            if (node != nullptr) {
                node->prev = newNode;
            } else {
                tail = newNode;
            }

            previous = newNode;
            ++count;
        }
    }

    void erase() {
        int index, n;
        cin >> index >> n;

        if (index < 0 || index >= count || n <= 0 || n > count - index) {
            return;
        }

        Node* node = findCur(index);
        Node* previous = node->prev;

        for (int i = 0; i < n; ++i) {
            Node* next = node->next;
            delete node;
            node = next;
        }

        if (previous != nullptr) {
            previous->next = node;
        } else {
            head = node;
        }

        if (node != nullptr) {
            node->prev = previous;
        } else {
            tail = previous;
        }

        count -= n;
    }

    void get() const {
        int index;
        cin >> index;

        if (index < 0 || index >= count) {
            cout << "Error\n";
            return;
        }

        cout << findCur(index)->key << '\n';
    }

    void set() {
        int index;
        T key;
        cin >> index >> key;

        if (index < 0 || index >= count) {
            return;
        }

        findCur(index)->key = key;
    }

    int size() const {
        return count;
    }

    void printList() const {
        for (Node* node = head; node != nullptr; node = node->next) {
            cout << node->key << ' ';
        }

        cout << '\n';
    }
};

int main() {
    List<int> list;

    int q;
    cin >> q;

   for (int i = 0; i < q; ++i) {
        string command;
        cin >> command;

        if (command == "insert") {
            list.insert();
        }
        else if (command == "erase") {
            list.erase();
        }
        else if (command == "size") {
            cout << list.size() << '\n';
        }
        else if (command == "get") {
            list.get();
        }
        else if (command == "set") {
            list.set();
        }
        else if (command == "print") {
            list.printList();
        }
    }

    return 0;
}