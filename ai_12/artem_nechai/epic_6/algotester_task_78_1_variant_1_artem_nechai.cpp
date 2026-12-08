/*
Алготестер, варіант 1_1
Нечай Артем
ШІ-12
*/
#include <iostream>

using namespace std;

struct Node {
    int value;
    Node* prev = nullptr;
    Node* next = nullptr;

    Node (const int value_set) : value(value_set) {}
};

struct DoubleLinkList {
    Node* head = nullptr;
    Node* tail = nullptr;
    int list_size = 0;

    ~DoubleLinkList() {
        Node* node = head;
        while (node != nullptr) {
            Node* t= node->next;
            delete node;
            node = t;
        }
    }
};
    
void insert(DoubleLinkList& list, int index, int n, istream& input) {
    Node* node_start_prev;
    Node* node_end_next;
    
    if (index < list.list_size) {
        node_end_next = list.head;
        for (int i = 0; i < index; ++i)
            node_end_next = node_end_next->next;
        node_start_prev = node_end_next->prev;
    } else {
        node_start_prev = list.tail;
        node_end_next = nullptr;
    }

    for (int i = 0; i < n; ++i) {
        int value_set;
        input >> value_set;
        Node* node_new = new Node(value_set);

        node_new->prev = node_start_prev;
        node_new->next = node_end_next;

        if (node_end_next == nullptr) list.tail = node_new;
        else node_end_next->prev = node_new;

        if (node_start_prev == nullptr) list.head = node_new;
        else node_start_prev->next = node_new;

        node_start_prev = node_new;
    }

    list.list_size += n;
}


void erase(DoubleLinkList& list, int index, int n) {
    Node* node = list.head;
    for (int i = 0; i < index; ++i)
        node = node->next;

    Node* node_start_prev = node->prev;        
    if (index + n >= list.list_size) list.tail = node_start_prev;

    Node* node_end_next = nullptr;
    for (int i = 0; i < n; ++i) {
        Node* t = node->next;
        if (i+1 == n) node_end_next = t;
        delete node;
        node = t;
    }

    if (node_start_prev != nullptr)
        node_start_prev->next = node_end_next;
    if (node_end_next != nullptr)
        node_end_next->prev = node_start_prev;

    if (index == 0) list.head = node;
    
    list.list_size -= n;
}

int size(DoubleLinkList& list) {
    return list.list_size;
}

int get(DoubleLinkList& list, int index) {
    Node* node = list.head;
    for (int i = 0; i < index; ++i)
        node = node->next;
    return node->value;
}

void set(DoubleLinkList& list, int index, const int value_set) {
    Node* node = list.head;
    for (int i = 0; i < index; ++i)
        node = node->next;
    node->value = value_set;
}

ostream& operator<<(ostream& os, const DoubleLinkList& list) {
    Node* node = list.head;
    while (node != nullptr) {
        os << node->value;
        node = node->next;
        if (node != nullptr) os << ' ';
    }
    return os;
}

void print(DoubleLinkList& list) {
    cout << list << "\n";
}

int main() {
    DoubleLinkList list;

    char input[32];

    int q;
    cin >> q;
    for (int i = 0; i < q; ++i) {
        scanf(" %s", input);
        char c = input[0];

        if (c == 'i') {
            int index, n;
            cin >> index >> n;
            insert(list, index, n, cin);
        }
        else if (c == 'e') {
            int index, n;
            cin >> index >> n;
            erase(list, index, n);
        }
        else if (c == 's' && input[1] == 'i') {
            cout << size(list) << "\n";
        }
        else if (c == 'g') {
            int index;
            cin >> index;
            cout << get(list, index) << "\n";
        }
        else if (c == 's' && input[1] == 'e') {
            int index, value;
            cin >> index >> value;
            set(list, index, value);
        }
        else if (c == 'p') {
            print(list);
        }
    }

    return 0;
}