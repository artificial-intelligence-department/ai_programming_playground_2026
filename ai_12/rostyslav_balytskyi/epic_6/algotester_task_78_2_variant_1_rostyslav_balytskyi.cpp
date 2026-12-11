// Algotester Lab 78v1 - двозв'язний список, розв'язок 2: власна реалізація без STL.
// Структура написана як шаблон класу, параметр - int.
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

    // Вузол за індексом (0 .. count - 1); NULL, якщо індекс поза межами
    Node *nodeAt(int index) const {
        if (index < 0 || index >= count) {
            return NULL;
        }
        Node *p;
        if (index < count / 2) {            // йдемо з голови
            p = head;
            for (int i = 0; i < index; i++) {
                p = p->next;
            }
        } else {                            // або з хвоста - так швидше
            p = tail;
            for (int i = count - 1; i > index; i--) {
                p = p->prev;
            }
        }
        return p;
    }

    // Вставка нового вузла перед вузлом before (NULL означає вставку в кінець)
    void insertBefore(Node *before, const T &value) {
        Node *node = new Node;
        node->value = value;
        node->next = before;
        if (before != NULL) {
            node->prev = before->prev;
            before->prev = node;
        } else {
            node->prev = tail;
            tail = node;
        }
        if (node->prev != NULL) {
            node->prev->next = node;
        } else {
            head = node;
        }
        count++;
    }

    // Вилучення вузла зі списку
    void removeNode(Node *node) {
        if (node->prev != NULL) {
            node->prev->next = node->next;
        } else {
            head = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        } else {
            tail = node->prev;
        }
        delete node;
        count--;
    }

public:
    DoublyLinkedList() : head(NULL), tail(NULL), count(0) {}

    // Копіювання не потрібне, тому забороняємо його
    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    ~DoublyLinkedList() {
        Node *p = head;
        while (p != NULL) {
            Node *next = p->next;
            delete p;
            p = next;
        }
    }

    int size() const {
        return count;
    }

    // Вставка масиву values з n елементів перед елементом index
    void insert(int index, const T *values, int n) {
        Node *before = nodeAt(index);       // index == size -> NULL -> вставка в кінець
        for (int i = 0; i < n; i++) {
            insertBefore(before, values[i]);
        }
    }

    // Видалення n елементів, починаючи з index
    void erase(int index, int n) {
        Node *p = nodeAt(index);
        for (int i = 0; i < n && p != NULL; i++) {
            Node *next = p->next;
            removeNode(p);
            p = next;
        }
    }

    T get(int index) const {
        return nodeAt(index)->value;
    }

    void set(int index, const T &value) {
        nodeAt(index)->value = value;
    }

    // Вивід усіх елементів через пробіл
    friend ostream &operator<<(ostream &os, const DoublyLinkedList<T> &list) {
        for (Node *p = list.head; p != NULL; p = p->next) {
            os << p->value;
            if (p->next != NULL) {
                os << " ";
            }
        }
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) {
        return 0;
    }
    DoublyLinkedList<int> list;
    for (int k = 0; k < q; k++) {
        char cmd[16];
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int index, n;
            cin >> index >> n;
            int *values = new int[n > 0 ? n : 1];
            for (int i = 0; i < n; i++) {
                cin >> values[i];
            }
            list.insert(index, values, n);
            delete[] values;
        } else if (strcmp(cmd, "erase") == 0) {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        } else if (strcmp(cmd, "size") == 0) {
            cout << list.size() << "\n";
        } else if (strcmp(cmd, "get") == 0) {
            int index;
            cin >> index;
            cout << list.get(index) << "\n";
        } else if (strcmp(cmd, "set") == 0) {
            int index, value;
            cin >> index >> value;
            list.set(index, value);
        } else if (strcmp(cmd, "print") == 0) {
            cout << list << "\n";
        }
    }
    return 0;
}