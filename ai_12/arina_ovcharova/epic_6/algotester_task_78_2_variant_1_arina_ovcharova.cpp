// Algotester Lab 78, варіант 1 (завдання 2) - двозв'язний список як шаблон класу
// без STL: template <typename T> class DoublyLinkedList, використовується з параметром int
// запити: insert, erase, size, get, set, print (вивід через перевантажений оператор <<)

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        Node *prev;
        Node *next;
    };

    Node *head;
    Node *tail;
    int count;

    // вузол за індексом (з нуля); іду з того кінця, який ближчий
    Node *nodeAt(int index) const {
        if (index < count / 2) {
            Node *p = head;
            for (int i = 0; i < index; i++) p = p->next;
            return p;
        }
        Node *p = tail;
        for (int i = count - 1; i > index; i--) p = p->prev;
        return p;
    }

public:
    DoublyLinkedList() : head(NULL), tail(NULL), count(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    // копіювати список не потрібно - забороняю, щоб не було подвійного delete
    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    // вставка n значень так, щоб перше стало на позицію index
    void insert(int index, int n, const T *values) {
        if (n <= 0) return;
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
        Node *after = (index == count) ? NULL : nodeAt(index);
        Node *before = (after == NULL) ? tail : after->prev;
        first->prev = before;
        last->next = after;
        if (before != NULL) before->next = first;
        else head = first;
        if (after != NULL) after->prev = last;
        else tail = last;
        count += n;
    }

    // видалення n елементів починаючи з index
    void erase(int index, int n) {
        if (n <= 0) return;
        Node *p = nodeAt(index);
        Node *before = p->prev;
        for (int i = 0; i < n; i++) {
            Node *del = p;
            p = p->next;
            delete del;
        }
        if (before != NULL) before->next = p;
        else head = p;
        if (p != NULL) p->prev = before;
        else tail = before;
        count -= n;
    }

    int size() const { return count; }

    T get(int index) const { return nodeAt(index)->value; }

    void set(int index, const T &value) { nodeAt(index)->value = value; }

    void clear() {
        while (head != NULL) {
            Node *del = head;
            head = head->next;
            delete del;
        }
        tail = NULL;
        count = 0;
    }

    // оператор виводу має доступ до вузлів
    template <typename U>
    friend ostream &operator<<(ostream &os, const DoublyLinkedList<U> &list);
};

template <typename U>
ostream &operator<<(ostream &os, const DoublyLinkedList<U> &list) {
    for (typename DoublyLinkedList<U>::Node *p = list.head; p != NULL; p = p->next) {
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
    DoublyLinkedList<int> list;
    char cmd[16];
    for (int t = 0; t < q; t++) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int *values = new int[n > 0 ? n : 1];
            for (int i = 0; i < n; i++) cin >> values[i];
            list.insert(index, n, values);
            delete[] values;
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << list.size() << '\n';
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << list.get(index) << '\n';
        } else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            list.set(index, value);
        } else if (strcmp(cmd, "print") == 0) {
            cout << list << '\n';
        }
    }
    return 0;
}
