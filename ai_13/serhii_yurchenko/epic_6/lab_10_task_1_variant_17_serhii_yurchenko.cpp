#include <iostream>
#include <cstring>
#include <string>
using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};

void add(Node*& head, Node*& tail, const string& key, bool atFront) {
    char* copy = new char[key.size() + 1];
    strcpy(copy, key.c_str());
    Node* node = new Node{copy, nullptr, nullptr};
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
        string key;
        if (!getline(cin, key) || key.empty()) return false;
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
    string key;
    cout << "Кількість початкових ключів, потім ключі окремими рядками:\n";
    if (!(cin >> count) || count < 0) return 1;
    getline(cin, key);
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
    getline(cin, key);
    for (int i = 0; i < extra; ++i) {
        if (!getline(cin, key) || key.empty()) {
            clearList(head, tail);
            return 1;
        }
        add(head, tail, key, true);
        cout << "Після вставлення: ";
        printList(head);
    }
    clearList(head, tail);
}
