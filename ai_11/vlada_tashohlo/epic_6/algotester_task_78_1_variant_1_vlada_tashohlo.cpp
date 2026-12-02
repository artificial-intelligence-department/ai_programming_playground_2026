
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
    Node* tail;
    int size;
};

// Створення списку
void createList(List& list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Вставка елементів
void insert(List& list, int index, int n) {
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;

        Node* node = new Node;
        node->data = value;
        node->next = nullptr;
        node->prev = nullptr;

        if (list.size == 0) {
            list.head = node;
            list.tail = node;
        }
        else if (index == list.size) {
            node->prev = list.tail;
            list.tail->next = node;
            list.tail = node;
        }
        else {
            Node* current = list.head;

            for (int j = 0; j < index; j++) {
                current = current->next;
            }

            node->next = current;
            node->prev = current->prev;

            if (current->prev != nullptr) {
                current->prev->next = node;
            }
            else {
                list.head = node;
            }

            current->prev = node;
        }

        index++;
        list.size++;
    }
}

// Видалення n елементів починаючи з index
void erase(List& list, int index, int n) {
    Node* current = list.head;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    for (int i = 0; i < n; i++) {
        Node* nextNode = current->next;

        if (current->prev != nullptr) {
            current->prev->next = current->next;
        }
        else {
            list.head = current->next;
        }

        if (current->next != nullptr) {
            current->next->prev = current->prev;
        }
        else {
            list.tail = current->prev;
        }

        delete current;
        current = nextNode;
        list.size--;
    }
}

// Отримання елемента
int get(List& list, int index) {
    Node* current = list.head;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    return current->data;
}

// Зміна елемента
void set(List& list, int index, int value) {
    Node* current = list.head;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    current->data = value;
}

// Виведення списку через перегрузку оператора <<
ostream& operator<<(ostream& out, List& list) {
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
void destroyList(List& list) {
    Node* current = list.head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main() {
    List list;
    createList(list);

    int Q;
    cin >> Q;

    while (Q--) {
        string command;
        cin >> command;

        if (command == "insert") {
            int index, n;
            cin >> index >> n;
            insert(list, index, n);
        }
        else if (command == "erase") {
            int index, n;
            cin >> index >> n;
            erase(list, index, n);
        }
        else if (command == "size") {
            cout << list.size << endl;
        }
        else if (command == "get") {
            int index;
            cin >> index;
            cout << get(list, index) << endl;
        }
        else if (command == "set") {
            int index, value;
            cin >> index >> value;
            set(list, index, value);
        }
        else if (command == "print") {
            cout << list << endl;
        }
    }

    destroyList(list);
    return 0;
}