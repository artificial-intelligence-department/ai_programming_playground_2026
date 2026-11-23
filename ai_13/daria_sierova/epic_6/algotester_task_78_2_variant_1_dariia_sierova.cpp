// шаблон класу
#include <iostream>
#include <string>
using namespace std;

template <typename T>
struct DoublyList {
    struct Node {
        T data;
        Node *prev;
        Node *next;
    };

    Node *head = nullptr;
    Node *tail = nullptr;
    int sz = 0;

    //отримання вузла за індексом
    Node* getNode(int index) const {
        Node *cur = head;
        for (int i = 0; i < index; i++) {
            cur = cur->next;
        }
        return cur;
    }

    // 1 insert
    void insert(int index, int N) {
        if (N <= 0) return;

        Node *subHead = nullptr;
        Node *subTail = nullptr;
        for (int i = 0; i < N; i++) {
            T val;
            cin >> val;
            Node *newNode = new Node{val, subTail, nullptr};
            if (subHead == nullptr) {
                subHead = subTail = newNode;
            } else {
                subTail->next = newNode;
                subTail = newNode;
            }
        }

        if (sz == 0) {
            head = subHead;
            tail = subTail;
        } else if (index == 0) {
            subTail->next = head;
            head->prev = subTail;
            head = subHead;
        } else if (index == sz) {
            tail->next = subHead;
            subHead->prev = tail;
            tail = subTail;
        } else {
            Node *rightNode = getNode(index);
            Node *leftNode = rightNode->prev;

            leftNode->next = subHead;
            subHead->prev = leftNode;

            subTail->next = rightNode;
            rightNode->prev = subTail;
        }

        sz += N;
    }

    // 2 erase n ел з індексу
    void erase(int index, int n) {
        if (n <= 0 || sz == 0) return;

        Node *firstDel = getNode(index);
        Node *before = firstDel->prev;

        Node *cur = firstDel;
        for (int i = 0; i < n; i++) {
            Node *nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        Node *after = cur;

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

        sz -= n;
    }

    // 3 розмір списку
    int size() const {
        return sz;
    }

    // 4 значення i-го елемента
    T get(int index) const {
        return getNode(index)->data;
    }

    // 5 модифікація значення i-го елемента
    void set(int index, const T &val) {
        getNode(index)->data = val;
    }

    // 6 звільнення пам'яті
    void clear() {
        while (head != nullptr) {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        sz = 0;
    }
};

// оператор
template <typename T>
ostream& operator<<(ostream &os, const DoublyList<T> &list) {
    typename DoublyList<T>::Node *cur = list.head;
    while (cur != nullptr) {
        os << cur->data;
        if (cur->next != nullptr) os << " ";
        cur = cur->next;
    }
    return os;
}

int main() {
    int Q;
    if (!(cin >> Q)) return 0;

    DoublyList<int> list;

    while (Q--) {
        string cmd;
        cin >> cmd;

        if (cmd == "insert") {
            int index, N;
            cin >> index >> N;
            list.insert(index, N);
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

    list.clear();
    return 0;
}