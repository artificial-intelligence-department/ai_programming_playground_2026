// Algotester Lab 78v1 - двозв'язний список, розв'язок 1: власна структура
#include <iostream>
#include <string>
using namespace std;

// Вузол двозв'язного списку
struct Node {
    int value;
    Node *prev;
    Node *next;
};

// Сама структура списку
struct DoublyList {
    Node *head = nullptr;
    Node *tail = nullptr;
    int count = 0;
};

// Пошук вузла за індексом
Node *nodeAt(const DoublyList &data, int index) {
    if (index < 0 || index >= data.count) {
        return nullptr;
    }
    Node *p;
    if (index < data.count / 2) {           // з початку, якщо індекс у першій половині
        p = data.head;
        for (int i = 0; i < index; i++) {
            p = p->next;
        }
    } else {                                // з кінця, якщо індекс у другій половині
        p = data.tail;
        for (int i = data.count - 1; i > index; i--) {
            p = p->prev;
        }
    }
    return p;
}

// Вставка одного елемента на позицію index
void insertOne(DoublyList &data, int index, int value) {
    Node *before = nodeAt(data, index);     // якщо index == data.count, поверне nullptr (вставка в кінець)
    Node *node = new Node;
    node->value = value;
    node->next = before;

    if (before != nullptr) {
        node->prev = before->prev;
        before->prev = node;
    } else {
        node->prev = data.tail;
        data.tail = node;
    }

    if (node->prev != nullptr) {
        node->prev->next = node;
    } else {
        data.head = node;
    }
    data.count++;
}

// Видалення n елементів, починаючи з індексу index
void eraseRange(DoublyList &data, int index, int n) {
    Node *p = nodeAt(data, index);
    for (int i = 0; i < n && p != nullptr; i++) {
        Node *nextNode = p->next;

        if (p->prev != nullptr) {
            p->prev->next = p->next;
        } else {
            data.head = p->next;
        }

        if (p->next != nullptr) {
            p->next->prev = p->prev;
        } else {
            data.tail = p->prev;
        }

        delete p;
        data.count--;
        p = nextNode;
    }
}

// Вивід списку через перевантаження оператора
ostream &operator<<(ostream &os, const DoublyList &data) {
    bool first = true;
    for (Node *p = data.head; p != nullptr; p = p->next) {
        if (!first) {
            os << " ";
        }
        os << p->value;
        first = false;
    }
    return os;
}

// Очищення пам'яті в кінці програми
void clearList(DoublyList &data) {
    Node *p = data.head;
    while (p != nullptr) {
        Node *nextNode = p->next;
        delete p;
        p = nextNode;
    }
    data.head = nullptr;
    data.tail = nullptr;
    data.count = 0;
}

int main() {

    int q;
    if (!(cin >> q)) {
        return 0;
    }

    DoublyList data;

    for (int k = 0; k < q; k++) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int index, n;
            cin >> index >> n;
            for (int i = 0; i < n; i++) {
                int x;
                cin >> x;
                insertOne(data, index + i, x);
            }
        } else if (cmd == "erase") {
            int index, n;
            cin >> index >> n;
            eraseRange(data, index, n);
        } else if (cmd == "size") {
            cout << data.count << "\n";
        } else if (cmd == "get") {
            int index;
            cin >> index;
            cout << nodeAt(data, index)->value << "\n";
        } else if (cmd == "set") {
            int index, value;
            cin >> index >> value;
            nodeAt(data, index)->value = value;
        } else if (cmd == "print") {
            cout << data << "\n";
        }
    }

    clearList(data);
    return 0;
}