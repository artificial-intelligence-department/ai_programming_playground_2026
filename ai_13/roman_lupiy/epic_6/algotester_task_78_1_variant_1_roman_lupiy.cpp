#include <iostream>

struct Node {
    int data;
    Node* prev;
    Node* next;
};

struct DoublyLinkedList {
    Node* head;
    Node* tail;
    int sz;
};

void initList(DoublyLinkedList& list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.sz = 0;
}

Node* createNode(int value) {
    Node* node = new Node;
    node->data = value;
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

Node* getNode(const DoublyLinkedList& list, int index) {
    if (index < list.sz / 2) {
        Node* curr = list.head;
        for (int i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr;
    } else {
        Node* curr = list.tail;
        for (int i = list.sz - 1; i > index; --i) {
            curr = curr->prev;
        }
        return curr;
    }
}

void insert(DoublyLinkedList& list, int index, const int* arr, int count) {
    if (count <= 0 || index < 0 || index > list.sz) {
        return;
    }

    // Формуємо ланцюжок нових вузлів
    Node* first = createNode(arr[0]);
    Node* last = first;
    for (int i = 1; i < count; ++i) {
        Node* node = createNode(arr[i]);
        last->next = node;
        node->prev = last;
        last = node;
    }

    if (list.sz == 0) {
        list.head = first;
        list.tail = last;
    } else if (index == 0) {
        last->next = list.head;
        list.head->prev = last;
        list.head = first;
    } else if (index == list.sz) {
        list.tail->next = first;
        first->prev = list.tail;
        list.tail = last;
    } else {
        Node* curr = getNode(list, index);
        Node* before = curr->prev;

        before->next = first;
        first->prev = before;

        last->next = curr;
        curr->prev = last;
    }

    list.sz += count;
}

void erase(DoublyLinkedList& list, int index, int count) {
    if (count <= 0 || list.sz == 0 || index < 0 || index >= list.sz) {
        return;
    }
    if (count > list.sz - index) {
        count = list.sz - index;
    }

    Node* curr = getNode(list, index);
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
        list.head = after;
    }

    if (after != nullptr) {
        after->prev = before;
    } else {
        list.tail = before;
    }

    list.sz -= count;
}

int getSize(const DoublyLinkedList& list) {
    return list.sz;
}

int getAt(const DoublyLinkedList& list, int index) {
    return getNode(list, index)->data;
}

void setAt(DoublyLinkedList& list, int index, int value) {
    getNode(list, index)->data = value;
}

void clearList(DoublyLinkedList& list) {
    Node* curr = list.head;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.sz = 0;
}

std::ostream& operator<<(std::ostream& os, const DoublyLinkedList& list) {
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

    DoublyLinkedList list;
    initList(list);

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
                insert(list, index, arr, n);
                delete[] arr;
            }
        } else if (strEqual(cmd, "erase")) {
            int index, n;
            std::cin >> index >> n;
            erase(list, index, n);
        } else if (strEqual(cmd, "size")) {
            std::cout << getSize(list) << '\n';
        } else if (strEqual(cmd, "get")) {
            int index;
            std::cin >> index;
            std::cout << getAt(list, index) << '\n';
        } else if (strEqual(cmd, "set")) {
            int index, value;
            std::cin >> index >> value;
            setAt(list, index, value);
        } else if (strEqual(cmd, "print")) {
            std::cout << list << '\n';
        }
    }

    clearList(list);
    return 0;
}