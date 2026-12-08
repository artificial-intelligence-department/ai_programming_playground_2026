/*
Алготестер, варіант 1_2
Нечай Артем
ШІ-12
*/
#include <iostream>

using namespace std;

template <typename T> 
class DoubleLinkList {
private:
    struct Node {
        T value;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node (const T& value_set) : value(value_set) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int list_size = 0;

public:
    ~DoubleLinkList() {
        Node* node = head;
        while (node != nullptr) {
            Node* t= node->next;
            delete node;
            node = t;
        }
    }
    
    void insert(int index, int n, istream& input) {
        Node* node_start_prev;
        Node* node_end_next;
        
        if (index < list_size) {
            node_end_next = head;
            for (int i = 0; i < index; ++i)
                node_end_next = node_end_next->next;
            node_start_prev = node_end_next->prev;
        } else {
            node_start_prev = tail;
            node_end_next = nullptr;
        }

        for (int i = 0; i < n; ++i) {
            T value_set;
            input >> value_set;
            Node* node_new = new Node(value_set);

            node_new->prev = node_start_prev;
            node_new->next = node_end_next;

            if (node_end_next == nullptr) tail = node_new;
            else node_end_next->prev = node_new;

            if (node_start_prev == nullptr) head = node_new;
            else node_start_prev->next = node_new;

            node_start_prev = node_new;
        }

        list_size += n;
    }


    void erase(int index, int n) {
        Node* node = head;
        for (int i = 0; i < index; ++i)
            node = node->next;

        Node* node_start_prev = node->prev;        
        if (index + n >= list_size) tail = node_start_prev;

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

        if (index == 0) head = node;
        
        list_size -= n;
    }

    int size() const {
        return list_size;
    }

    T get(int index) const {
        Node* node = head;
        for (int i = 0; i < index; ++i)
            node = node->next;
        return node->value;
    }

    void set(int index, const T& value_set) {
        Node* node = head;
        for (int i = 0; i < index; ++i)
            node = node->next;
        node->value = value_set;
    }

    // Без нього не можна отримати значення з private
    friend ostream& operator<<(ostream& os, const DoubleLinkList<T>& list) {
        Node* node = list.head;
        while (node != nullptr) {
            os << node->value;
            node = node->next;
            if (node != nullptr) os << ' ';
        }
        return os;
    }

    void print() {
        cout << *this << "\n";
    }
};

int main() {
    DoubleLinkList<int> list;

    char input[32];
    int q;
    cin >> q;
    for (int i = 0; i < q; ++i) {
        scanf(" %s", input);
        char c = input[0];

        if (c == 'i') {
            int index, n;
            cin >> index >> n;
            list.insert(index, n, cin);
        }
        else if (c == 'e') {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        }
        else if (c == 's' && input[1] == 'i') {
            cout << list.size() << "\n";
        }
        else if (c == 'g') {
            int index;
            cin >> index;
            cout << list.get(index) << "\n";
        }
        else if (c == 's' && input[1] == 'e') {
            int index, value;
            cin >> index >> value;
            list.set(index, value);
        }
        else if (c == 'p') {
            list.print();
        }
    }

    return 0;
}