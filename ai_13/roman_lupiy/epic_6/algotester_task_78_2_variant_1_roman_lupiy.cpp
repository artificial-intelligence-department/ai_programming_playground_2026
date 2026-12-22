#include <iostream>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int sz;

    Node* getNode(int index) const {
        if (index < sz / 2) {
            Node* curr = head;
            for (int i = 0; i < index; ++i) {
                curr = curr->next;
            }
            return curr;
        } else {
            Node* curr = tail;
            for (int i = sz - 1; i > index; --i) {
                curr = curr->prev;
            }
            return curr;
        }
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    ~DoublyLinkedList() {
        clear();
    }

    void insert(int index, const T* arr, int count) {
        if (count <= 0 || index < 0 || index > sz) {
            return;
        }

        // Формуємо ланцюжок нових вузлів
        Node* first = new Node(arr[0]);
        Node* last = first;
        for (int i = 1; i < count; ++i) {
            Node* node = new Node(arr[i]);
            last->next = node;
            node->prev = last;
            last = node;
        }

        if (sz == 0) {
            head = first;
            tail = last;
        } else if (index == 0) {
            last->next = head;
            head->prev = last;
            head = first;
        } else if (index == sz) {
            tail->next = first;
            first->prev = tail;
            tail = last;
        } else {
            Node* curr = getNode(index);
            Node* before = curr->prev;

            before->next = first;
            first->prev = before;

            last->next = curr;
            curr->prev = last;
        }

        sz += count;
    }

    void erase(int index, int count) {
        if (count <= 0 || sz == 0 || index < 0 || index >= sz) {
            return;
        }
        if (count > sz - index) {
            count = sz - index;
        }

        Node* curr = getNode(index);
        Node* before = curr->prev;

        for (int i = 0; i < count; ++i) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        Node* after = curr;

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

        sz -= count;
    }

    int size() const {
        return sz;
    }

    T get(int index) const {
        return getNode(index)->data;
    }

    void set(int index, const T& value) {
        getNode(index)->data = value;
    }

    void clear() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        sz = 0;
    }

    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList<T>& list) {
        Node* curr = list.head;
        while (curr != nullptr) {
            os << curr->data;
            if (curr->next != nullptr) {
                os << ' ';
            }
            curr = curr->next;
        }
        return os;
    }
};

bool strEqual(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        ++i;
    }
    return a[i] == b[i];
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    if (!(std::cin >> q)) {
        return 0;
    }

    DoublyLinkedList<int> list;

    char cmd[32];
    for (int i = 0; i < q; ++i) {
        std::cin >> cmd;
        if (strEqual(cmd, "insert")) {
            int index, n;
            std::cin >> index >> n;
            if (n > 0) {
                int* arr = new int[n];
                for (int j = 0; j < n; ++j) {
                    std::cin >> arr[j];
                }
                list.insert(index, arr, n);
                delete[] arr;
            }
        } else if (strEqual(cmd, "erase")) {
            int index, n;
            std::cin >> index >> n;
            list.erase(index, n);
        } else if (strEqual(cmd, "size")) {
            std::cout << list.size() << '\n';
        } else if (strEqual(cmd, "get")) {
            int index;
            std::cin >> index;
            std::cout << list.get(index) << '\n';
        } else if (strEqual(cmd, "set")) {
            int index, value;
            std::cin >> index >> value;
            list.set(index, value);
        } else if (strEqual(cmd, "print")) {
            std::cout << list << '\n';
        }
    }

    return 0;
}