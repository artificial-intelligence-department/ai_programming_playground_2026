#include <iostream>
using namespace std;

template <typename T>
class List {
    class Node {
    public:
        T value;
        Node* prev;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int length = 0;

    Node* nodeAt(int index) const {
        if (index == length) return nullptr;

        // Шукаємо від ближчого кінця списку.
        if (index < length / 2) {
            Node* p = head;
            for (int i = 0; i < index; ++i)
                p = p->next;
            return p;
        }

        Node* p = tail;
        for (int i = length - 1; i > index; --i)
            p = p->prev;
        return p;
    }

public:
    List() = default;

    // Забороняємо копіювання вказівників, щоб уникнути
    // подвійного видалення одних і тих самих вузлів.
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    ~List() {
        erase(0, length);
    }

    void insert(int index, int n, const T* values) {
        if (n == 0) return;

        Node* right = nodeAt(index);
        Node* left = right ? right->prev : tail;

        // Вставляємо перед right, зберігаючи порядок значень.
        for (int i = 0; i < n; ++i) {
            Node* p = new Node{values[i], left, right};

            if (left) left->next = p;
            else head = p;

            left = p;
        }

        if (right) right->prev = left;
        else tail = left;

        length += n;
    }

    void erase(int index, int n) {
        if (n == 0) return;

        Node* p = nodeAt(index);
        Node* left = p->prev;

        for (int i = 0; i < n; ++i) {
            Node* next = p->next;
            delete p;
            p = next;
        }

        // Відновлюємо зв'язки навколо видаленої ділянки.
        if (left) left->next = p;
        else head = p;

        if (p) p->prev = left;
        else tail = left;

        length -= n;
    }

    int size() const {
        return length;
    }

    T get(int index) const {
        return nodeAt(index)->value;
    }

    void set(int index, const T& value) {
        nodeAt(index)->value = value;
    }

    friend ostream& operator<<(ostream& out, const List& list) {
        for (Node* p = list.head; p; p = p->next) {
            if (p != list.head) out << ' ';
            out << p->value;
        }
        return out;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    List<int> list;
    int q;
    cin >> q;

    while (q--) {
        char command[7];
        cin >> command;

        if (command[0] == 'i') {
            int index, n;
            cin >> index >> n;

            int* values = new int[n];
            for (int i = 0; i < n; ++i)
                cin >> values[i];

            list.insert(index, n, values);
            delete[] values;
        } else if (command[0] == 'e') {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        } else if (command[0] == 's' && command[1] == 'i') {
            cout << list.size() << '\n';
        } else if (command[0] == 'g') {
            int index;
            cin >> index;
            cout << list.get(index) << '\n';
        } else if (command[0] == 's') {
            int index, value;
            cin >> index >> value;
            list.set(index, value);
        } else if (command[0] == 'p') {
            cout << list << '\n';
        }
    }

    return 0;
}