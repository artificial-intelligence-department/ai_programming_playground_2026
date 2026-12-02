
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
    };

    Node* head;
    Node* tail;
    int count;

    Node* getNode(int index) {
        Node* current = head;

        for (int i = 0; i < index; i++) {
            current = current->next;
        }

        return current;
    }

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // Вставка N елементів
    void insert(int index, int n) {
        for (int i = 0; i < n; i++) {
            T value;
            cin >> value;

            Node* node = new Node;
            node->data = value;
            node->next = nullptr;
            node->prev = nullptr;

            if (count == 0) {
                head = node;
                tail = node;
            }
            else if (index == count) {
                node->prev = tail;
                tail->next = node;
                tail = node;
            }
            else {
                Node* current = getNode(index);

                node->next = current;
                node->prev = current->prev;

                if (current->prev != nullptr) {
                    current->prev->next = node;
                }
                else {
                    head = node;
                }

                current->prev = node;
            }

            index++;
            count++;
        }
    }

    // Видалення N елементів
    void erase(int index, int n) {
        Node* current = getNode(index);

        for (int i = 0; i < n; i++) {
            Node* nextNode = current->next;

            if (current->prev != nullptr) {
                current->prev->next = current->next;
            }
            else {
                head = current->next;
            }

            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }
            else {
                tail = current->prev;
            }

            delete current;
            current = nextNode;
            count--;
        }
    }

    // Кількість елементів
    int size() {
        return count;
    }

    // Отримання значення
    T get(int index) {
        return getNode(index)->data;
    }

    // Зміна значення
    void set(int index, T value) {
        getNode(index)->data = value;
    }

    // Друк через перегрузку оператора <<
    friend ostream& operator<<(ostream& out, DoublyLinkedList<T>& list) {
        Node* current = list.head;

        while (current != nullptr) {
            out << current->data;

            if (current->next != nullptr) {
                out << " ";
            }

            current = current->next;
        }

        return out;
    }

    // Знищення списку
    ~DoublyLinkedList() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

int main() {
    DoublyLinkedList<int> list;

    int Q;
    cin >> Q;

    while (Q--) {
        string command;
        cin >> command;

        if (command == "insert") {
            int index, n;
            cin >> index >> n;
            list.insert(index, n);
        }
        else if (command == "erase") {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        }
        else if (command == "size") {
            cout << list.size() << endl;
        }
        else if (command == "get") {
            int index;
            cin >> index;
            cout << list.get(index) << endl;
        }
        else if (command == "set") {
            int index, value;
            cin >> index >> value;
            list.set(index, value);
        }
        else if (command == "print") {
            cout << list << endl;
        }
    }

    return 0;
}