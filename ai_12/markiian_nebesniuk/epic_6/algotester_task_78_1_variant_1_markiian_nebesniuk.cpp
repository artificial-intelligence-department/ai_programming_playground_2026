#include <iostream>
#include <cstring>

using namespace std;

// Вузол двозв'язного списку
struct Node {
    int val;
    Node *prev;
    Node *next;
};

// Структура двозв'язного списку
struct DoublyLinkedList {
    Node *head = nullptr;
    Node *tail = nullptr;
    int sz = 0;
};

// Пошук вузла за індексом від початку списку
Node *getNode(const DoublyLinkedList &list, int index) {
    Node *cur = list.head;
    for (int i = 0; i < index; i++) cur = cur->next;
    return cur;
}

// Вставка n елементів на позицію index
void insertRange(DoublyLinkedList &list, int index, int n) {
    if (n == 0) return;

    // Будуємо окремий ланцюжок із нових вузлів
    Node *firstNew = nullptr;
    Node *lastNew = nullptr;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        Node *node = new Node{x, lastNew, nullptr};
        if (lastNew != nullptr) lastNew->next = node;
        else firstNew = node;
        lastNew = node;
    }

    // Вклеюємо ланцюжок у потрібне місце списку
    if (list.sz == 0) {
        list.head = firstNew;
        list.tail = lastNew;
    } else if (index == 0) {
        lastNew->next = list.head;
        list.head->prev = lastNew;
        list.head = firstNew;
    } else if (index == list.sz) {
        list.tail->next = firstNew;
        firstNew->prev = list.tail;
        list.tail = lastNew;
    } else {
        Node *rightNode = getNode(list, index);
        Node *leftNode = rightNode->prev;
        leftNode->next = firstNew;
        firstNew->prev = leftNode;
        lastNew->next = rightNode;
        rightNode->prev = lastNew;
    }

    list.sz += n;
}

// Видалення n елементів, починаючи з index
void eraseRange(DoublyLinkedList &list, int index, int n) {
    if (n == 0) return;

    Node *cur = getNode(list, index);
    Node *before = cur->prev;

    for (int i = 0; i < n; i++) {
        Node *nxt = cur->next;
        delete cur;
        cur = nxt;
    }

    // Зшиваємо краї після видаленого відрізка
    if (before != nullptr) before->next = cur;
    else list.head = cur;

    if (cur != nullptr) cur->prev = before;
    else list.tail = before;

    list.sz -= n;
}

// Повне очищення пам'яті списку
void clearList(DoublyLinkedList &list) {
    while (list.head != nullptr) {
        Node *tmp = list.head;
        list.head = list.head->next;
        delete tmp;
    }
    list.tail = nullptr;
    list.sz = 0;
}

// Перевантаження оператора виводу для друку списку
ostream &operator<<(ostream &os, const DoublyLinkedList &list) {
    for (Node *cur = list.head; cur != nullptr; cur = cur->next) {
        os << cur->val;
        if (cur->next != nullptr) os << ' ';
    }
    return os;
}

int main() {
    int q;
    cin >> q;

    DoublyLinkedList list;
    char cmd[16];

    for (int i = 0; i < q; i++) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            insertRange(list, index, n);
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            eraseRange(list, index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << list.sz << endl;
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << getNode(list, index)->val << endl;
        } else if (strcmp(cmd, "set") == 0) {
            int index, val;
            cin >> index >> val;
            getNode(list, index)->val = val;
        } else if (strcmp(cmd, "print") == 0) {
            cout << list << endl;
        }
    }

    clearList(list);
    
    return 0;
}