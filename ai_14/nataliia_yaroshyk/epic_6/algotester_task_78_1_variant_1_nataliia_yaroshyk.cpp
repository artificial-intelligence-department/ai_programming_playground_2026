#include <iostream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

struct DoublyLinkedList {
    Node* head;
    Node* tail;
    int list_size;

    DoublyLinkedList() : head(nullptr), tail(nullptr), list_size(0) {}

    ~DoublyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next_node = current->next;
            delete current;
            current = next_node;
        }
    }

    int size() const {
        return list_size;
    }

    Node* get_node(int index) const {
        Node* current;
        if (index < list_size / 2) {
            current = head;
            for (int i = 0; i < index; ++i) {
                current = current->next;
            }
        } else {
            current = tail;
            for (int i = list_size - 1; i > index; --i) {
                current = current->prev;
            }
        }
        return current;
    }

    int get(int index) const {
        return get_node(index)->data;
    }

    void set(int index, int value) {
        get_node(index)->data = value;
    }

    // Вставка масиву з N елементів на позицію index
    void insert(int index, int n, const int* arr) {
        if (n == 0) return;

        // Створюємо ланцюжок із нових вузлів
        Node* sub_head = new Node(arr[0]);
        Node* sub_tail = sub_head;
        for (int i = 1; i < n; ++i) {
            Node* new_node = new Node(arr[i]);
            sub_tail->next = new_node;
            new_node->prev = sub_tail;
            sub_tail = new_node;
        }

        if (list_size == 0) {
            head = sub_head;
            tail = sub_tail;
        } else if (index == 0) {
            sub_tail->next = head;
            head->prev = sub_tail;
            head = sub_head;
        } else if (index == list_size) {
            tail->next = sub_head;
            sub_head->prev = tail;
            tail = sub_tail;
        } else {
            Node* target = get_node(index);
            Node* before = target->prev;

            before->next = sub_head;
            sub_head->prev = before;

            sub_tail->next = target;
            target->prev = sub_tail;
        }

        list_size += n;
    }

    // Видалення n елементів починаючи з позиції index
    void erase(int index, int n) {
        if (n == 0) return;

        Node* start_node = get_node(index);
        Node* before = start_node->prev;
        Node* current = start_node;

        for (int i = 0; i < n; ++i) {
            Node* next_node = current->next;
            delete current;
            current = next_node;
        }

        Node* after = current;

        if (before != nullptr) {
            before->next = after;
        } else {
            head = after;
        }

        if (after != nullptr) {
            after->prev = before;
        } else {
            tail = before;
        }

        list_size -= n;
    }

    // Перевантаження оператора виведення
    friend ostream& operator<<(ostream& os, const DoublyLinkedList& list) {
        Node* current = list.head;
        while (current != nullptr) {
            os << current->data;
            if (current->next != nullptr) {
                os << " ";
            }
            current = current->next;
        }
        return os;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    if (!(cin >> q)) return 0;

    DoublyLinkedList list;

    while (q--) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int index, n;
            cin >> index >> n;
            int* arr = new int[n];
            for (int i = 0; i < n; ++i) {
                cin >> arr[i];
            }
            list.insert(index, n, arr);
            delete[] arr;
        } else if (cmd == "erase") {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        } else if (cmd == "size") {
            cout << list.size() << "\n";
        } else if (cmd == "get") {
            int index;
            cin >> index;
            cout << list.get(index) << "\n";
        } else if (cmd == "set") {
            int index, val;
            cin >> index >> val;
            list.set(index, val);
        } else if (cmd == "print") {
            cout << list << "\n";
        }
    }

    return 0;
}