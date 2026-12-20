#include <iostream>
#include <cstring>
#include <limits>
using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};

char* readKey() {
    size_t capacity = 16;
    size_t length = 0;
    char* key = new char[capacity];
    char symbol;
    while (cin.get(symbol) && symbol != '\n') {
        if (length + 1 == capacity) {
            capacity *= 2;
            char* expanded = new char[capacity];
            memcpy(expanded, key, length);
            delete[] key;
            key = expanded;
        }
        key[length++] = symbol;
    }
    if (length == 0) {
        delete[] key;
        return nullptr;
    }
    key[length] = '\0';
    return key;
}

void add(Node*& head, Node*& tail, char* key, bool atFront) {
    // Вузол перебирає власність на рядок, прочитаний у readKey.
    Node* node = new Node{key, nullptr, nullptr};
    if (!head) {
        head = tail = node;
    } else if (atFront) {
        node->next = head;
        head->prev = node;
        head = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
}

bool createList(Node*& head, Node*& tail, int count) {
    for (int i = 0; i < count; ++i) {
        char* key = readKey();
        if (!key) return false;
        add(head, tail, key, false);
    }
    return true;
}

bool eraseAt(Node*& head, Node*& tail, int position) {
    if (position < 1) return false;
    Node* node = head;
    while (node && position > 1) {
        node = node->next;
        --position;
    }
    if (!node) return false;
    // Окремо оновлюємо межі, коли сусіда з відповідного боку немає.
    if (node->prev) node->prev->next = node->next;
    else head = node->next;
    if (node->next) node->next->prev = node->prev;
    else tail = node->prev;
    delete[] node->key;
    delete node;
    return true;
}

void printList(const Node* node) {
    if (!node) cout << "Список порожній";
    const char* separator = "";
    while (node) {
        cout << separator << node->key;
        separator = " -> ";
        node = node->next;
    }
    cout << '\n';
}

void clearList(Node*& head, Node*& tail) {
    while (head) eraseAt(head, tail, 1);
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;
    int count, position, extra;
    cout << "Кількість початкових ключів, потім ключі окремими рядками:\n";
    if (!(cin >> count) || count < 0) return 1;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (!createList(head, tail, count)) {
        clearList(head, tail);
        return 1;
    }
    cout << "Початковий список: ";
    printList(head);
    cout << "Номер для видалення і кількість нових ключів:\n";
    if (!(cin >> position >> extra) || extra < 0) {
        clearList(head, tail);
        return 1;
    }
    if (!eraseAt(head, tail, position)) cout << "Запис із таким номером відсутній.\n";
    cout << "Після видалення: ";
    printList(head);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < extra; ++i) {
        char* key = readKey();
        if (!key) {
            clearList(head, tail);
            return 1;
        }
        add(head, tail, key, true);
        cout << "Після вставлення: ";
        printList(head);
    }
    clearList(head, tail);
}
