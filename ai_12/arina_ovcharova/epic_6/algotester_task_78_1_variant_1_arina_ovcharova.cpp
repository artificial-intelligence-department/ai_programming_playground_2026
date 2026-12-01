// Algotester Lab 78, варіант 1 (завдання 1) - двозв'язний список як власна структура
// без STL: struct Node {value, prev, next}, struct List {head, tail, size} і функції
// запити: insert, erase, size, get, set, print (вивід через перевантажений оператор <<)

#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    int value;
    Node *prev;
    Node *next;
};

struct List {
    Node *head;
    Node *tail;
    int size;
};

void init(List &list) {
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
}

// вузол за індексом (з нуля); іду з того кінця, який ближчий
Node *nodeAt(const List &list, int index) {
    if (index < list.size / 2) {
        Node *p = list.head;
        for (int i = 0; i < index; i++) p = p->next;
        return p;
    }
    Node *p = list.tail;
    for (int i = list.size - 1; i > index; i--) p = p->prev;
    return p;
}

// вставка n значень так, щоб перше стало на позицію index
void insertAt(List &list, int index, int n, const int *values) {
    if (n <= 0) return;
    // будую окремий ланцюжок first ... last
    Node *first = NULL;
    Node *last = NULL;
    for (int i = 0; i < n; i++) {
        Node *node = new Node;
        node->value = values[i];
        node->prev = last;
        node->next = NULL;
        if (last == NULL) first = node;
        else last->next = node;
        last = node;
    }
    // сусіди ланцюжка: before - вузол index - 1, after - вузол index
    Node *after = (index == list.size) ? NULL : nodeAt(list, index);
    Node *before = (after == NULL) ? list.tail : after->prev;
    first->prev = before;
    last->next = after;
    if (before != NULL) before->next = first;
    else list.head = first;
    if (after != NULL) after->prev = last;
    else list.tail = last;
    list.size += n;
}

// видалення n елементів починаючи з index
void eraseAt(List &list, int index, int n) {
    if (n <= 0) return;
    Node *p = nodeAt(list, index);
    Node *before = p->prev;
    for (int i = 0; i < n; i++) {
        Node *del = p;
        p = p->next;
        delete del;
    }
    // p - перший вузол після видаленого відрізка
    if (before != NULL) before->next = p;
    else list.head = p;
    if (p != NULL) p->prev = before;
    else list.tail = before;
    list.size -= n;
}

void clear(List &list) {
    while (list.head != NULL) {
        Node *del = list.head;
        list.head = list.head->next;
        delete del;
    }
    list.tail = NULL;
    list.size = 0;
}

// вивід усіх елементів через пробіл
ostream &operator<<(ostream &os, const List &list) {
    for (Node *p = list.head; p != NULL; p = p->next) {
        if (p != list.head) os << ' ';
        os << p->value;
    }
    return os;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;
    List list;
    init(list);
    char cmd[16];
    for (int t = 0; t < q; t++) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int *values = new int[n > 0 ? n : 1];
            for (int i = 0; i < n; i++) cin >> values[i];
            insertAt(list, index, n, values);
            delete[] values;
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            eraseAt(list, index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << list.size << '\n';
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << nodeAt(list, index)->value << '\n';
        } else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            nodeAt(list, index)->value = value;
        } else if (strcmp(cmd, "print") == 0) {
            cout << list << '\n';
        }
    }
    clear(list);
    return 0;
}
