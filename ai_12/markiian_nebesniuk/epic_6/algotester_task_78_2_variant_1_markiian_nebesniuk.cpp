#include <iostream>
#include <cstring>

using namespace std;

// Шаблон класу двозв'язного списку
template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T val;
        Node *prev;
        Node *next;
    };

    Node *head;
    Node *tail;
    int sz;

    // Пошук вузла за індексом від початку списку
    Node *getNode(int index) const {
        Node *cur = head;
        for (int i = 0; i < index; i++) cur = cur->next;
        return cur;
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    // Деструктор автоматично звільняє всі вузли при знищенні об'єкта
    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node *tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        sz = 0;
    }

    // Вставка масиву з n елементів на позицію index
    void insert(int index, int n, const T *values) {
        if (n == 0) return;

        Node *firstNew = nullptr;
        Node *lastNew = nullptr;
        for (int i = 0; i < n; i++) {
            Node *node = new Node{values[i], lastNew, nullptr};
            if (lastNew != nullptr) lastNew->next = node;
            else firstNew = node;
            lastNew = node;
        }

        if (sz == 0) {
            head = firstNew;
            tail = lastNew;
        } else if (index == 0) {
            lastNew->next = head;
            head->prev = lastNew;
            head = firstNew;
        } else if (index == sz) {
            tail->next = firstNew;
            firstNew->prev = tail;
            tail = lastNew;
        } else {
            Node *rightNode = getNode(index);
            Node *leftNode = rightNode->prev;
            leftNode->next = firstNew;
            firstNew->prev = leftNode;
            lastNew->next = rightNode;
            rightNode->prev = lastNew;
        }

        sz += n;
    }

    // Видалення n елементів, починаючи з index
    void erase(int index, int n) {
        if (n == 0) return;

        Node *cur = getNode(index);
        Node *before = cur->prev;

        for (int i = 0; i < n; i++) {
            Node *nxt = cur->next;
            delete cur;
            cur = nxt;
        }

        if (before != nullptr) before->next = cur;
        else head = cur;

        if (cur != nullptr) cur->prev = before;
        else tail = before;

        sz -= n;
    }

    int size() const {
        return sz;
    }

    T get(int index) const {
        return getNode(index)->val;
    }

    void set(int index, const T &val) {
        getNode(index)->val = val;
    }

    // Перевантаження оператора << для виводу списку
    friend ostream &operator<<(ostream &os, const DoublyLinkedList<T> &list) {
        for (Node *cur = list.head; cur != nullptr; cur = cur->next) {
            os << cur->val;
            if (cur->next != nullptr) os << ' ';
        }
        return os;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    DoublyLinkedList<int> list;
    char cmd[16];

    for (int i = 0; i < q; i++) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int *arr = new int[n];
            for (int j = 0; j < n; j++) cin >> arr[j];
            list.insert(index, n, arr);
            delete[] arr;
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << list.size() << endl;
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << list.get(index) << endl;
        } else if (strcmp(cmd, "set") == 0) {
            int index, val;
            cin >> index >> val;
            list.set(index, val);
        } else if (strcmp(cmd, "print") == 0) {
            cout << list << endl;
        }
    }

    return 0;
}