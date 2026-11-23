//через структуру
#include <iostream>
#include <string>

using namespace std;

// вузол двозвязного списку
struct Node {
    int data;
    Node *prev;
    Node *next;
};

// структура двозвязного списку
struct DoublyList {
    Node *head = nullptr;
    Node *tail = nullptr;
    int sz = 0;
};

//отримати вказівник на вузол за індексом
Node* getNode(const DoublyList &list, int index) {
    Node *cur = list.head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur;
}

// 1 insert
void insert(DoublyList &list, int index, int N) {
    if (N <= 0) return;

    // спочатку збираємо новий підсписок із N елементів у окремий ланцюжок
    Node *subHead = nullptr;
    Node *subTail = nullptr;
    for (int i = 0; i < N; i++) {
        int val;
        cin >> val;
        Node *newNode = new Node{val, subTail, nullptr};
        if (subHead == nullptr) {
            subHead = subTail = newNode;
        } else {
            subTail->next = newNode;
            subTail = newNode;
        }
    }

    //вбудовуємо ланцюжок у головний список
    if (list.sz == 0) {
        // 1:список порожній
        list.head = subHead;
        list.tail = subTail;
    } else if (index == 0) {
        //2: вставка на самий початок
        subTail->next = list.head;
        list.head->prev = subTail;
        list.head = subHead;
    } else if (index == list.sz) {
        // 3: вставка в самий кінець
        list.tail->next = subHead;
        subHead->prev = list.tail;
        list.tail = subTail;
    } else {
        // 4: вставка в середину (перед rightNode)
        Node *rightNode = getNode(list, index);
        Node *leftNode = rightNode->prev;

        leftNode->next = subHead;
        subHead->prev = leftNode;

        subTail->next = rightNode;
        rightNode->prev = subTail;
    }

    list.sz += N;
}

// 2 erase
void erase(DoublyList &list, int index, int n) {
    if (n <= 0 || list.sz == 0) return;

    Node *firstDel = getNode(list, index);
    Node *before = firstDel->prev; // вузол перед видаленою ділянкою

    Node *cur = firstDel;
    for (int i = 0; i < n; i++) {
        Node *nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    // cur вказує на перший вузол після видаленої ділянки
    Node *after = cur;

    if (before != nullptr) {
        before->next = after;
    } else {
        list.head = after; // видаляли з самого початку
    }

    if (after != nullptr) {
        after->prev = before;
    } else {
        list.tail = before; // видаляли до самого кінця
    }

    list.sz -= n;
}

// 3 отримання розміру
int size(const DoublyList &list) {
    return list.sz;
}

// 4 значення i-го елемента
int get(const DoublyList &list, int index) {
    return getNode(list, index)->data;
}

// 5 модиф значення i-го елемента
void set(DoublyList &list, int index, int val) {
    getNode(list, index)->data = val;
}

// 6 оператор
ostream& operator<<(ostream &os, const DoublyList &list) {
    Node *cur = list.head;
    while (cur != nullptr) {
        os << cur->data;
        if (cur->next != nullptr) os << " ";
        cur = cur->next;
    }
    return os;
}

// звільнення памяті
void clear(DoublyList &list) {
    while (list.head != nullptr) {
        Node *temp = list.head;
        list.head = list.head->next;
        delete temp;
    }
    list.tail = nullptr;
    list.sz = 0;
}

int main() {
    int Q;
    if (!(cin >> Q)) return 0;

    DoublyList list;

    while (Q--) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int index, N;
            cin >> index >> N;
            insert(list, index, N);
        } else if (cmd == "erase") {
            int index, n;
            cin >> index >> n;
            erase(list, index, n);
        } else if (cmd == "size") {
            cout << size(list) << "\n";
        } else if (cmd == "get") {
            int index;
            cin >> index;
            cout << get(list, index) << "\n";
        } else if (cmd == "set") {
            int index, val;
            cin >> index >> val;
            set(list, index, val);
        } else if (cmd == "print") {
            cout << list << "\n";
        }
    }

    clear(list);
    return 0;
}