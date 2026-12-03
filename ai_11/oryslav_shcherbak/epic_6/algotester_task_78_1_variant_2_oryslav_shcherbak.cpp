#include <iostream>
#include <cstring>
using namespace std;

/*
 * Задача: Algotester Lab78v2 1
 * Щербак Орислав
 * Група ШІ-11
 */

struct Node {
    int value;
    Node* next;
};

struct LinkedList {
    Node* head = nullptr;
    int length = 0;
    int reserved = 1;
    ~LinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    int size() const {
        return length;
    }
    int capacity() const {
        return reserved;
    }
    Node* getNode(int index) {
        Node* p = head;
        for (int i = 0; i < index; i++) {
            p = p->next;
        }
        return p;
    }
    int& operator[](int index) {
        return getNode(index)->value;
    }
    void insert(int index, int count) {
        if (count == 0) {
            return;
        }
        Node* first = nullptr;
        Node* last = nullptr;
        for (int i = 0; i < count; i++) {
            Node* p = new Node;
            cin >> p->value;
            p->next = nullptr;
            if (first == nullptr) {
                first = p;
            } else {
                last->next = p;
            }
            last = p;
        }
        if (index == 0) {
            last->next = head;
            head = first;
        } else {
            Node* prev = getNode(index - 1);
            last->next = prev->next;
            prev->next = first;
        }
        length += count;
        while (reserved <= length) {
            reserved *= 2;
        }
    }
    void erase(int index, int count) {
        if (count == 0) {
            return;
        }
        Node* prev = nullptr;
        Node* current = head;
        if (index > 0) {
            prev = getNode(index - 1);
            current = prev->next;
        }
        for (int i = 0; i < count; i++) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        if (index == 0) {
            head = current;
        } else {
            prev->next = current;
        }
        length -= count;
    }
};

ostream& operator<<(ostream& output, const LinkedList& list) {
    Node* p = list.head;
    while (p != nullptr) {
        output << p->value;
        if (p->next != nullptr) {
            output << ' ';
        }
        p = p->next;
    }
    return output;
}

int main() {
    int q;
    cin >> q;
    LinkedList list;
    for (int i = 0; i < q; i++) {
        char command[16];
        cin >> command;
        if (strcmp(command, "insert") == 0) {
            int index, count;
            cin >> index >> count;
            list.insert(index, count);
        } else if (strcmp(command, "erase") == 0) {
            int index, count;
            cin >> index >> count;
            list.erase(index, count);
        } else if (strcmp(command, "size") == 0) {
            cout << list.size() << '\n';
        } else if (strcmp(command, "capacity") == 0) {
            cout << list.capacity() << '\n';
        } else if (strcmp(command, "get") == 0) {
            int index;
            cin >> index;
            cout << list[index] << '\n';
        } else if (strcmp(command, "set") == 0) {
            int index, value;
            cin >> index >> value;
            list[index] = value;
        } else if (strcmp(command, "print") == 0) {
            cout << list << '\n';
        }
    }

    return 0;
}