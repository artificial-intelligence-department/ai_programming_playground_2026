#include <iostream>
#include <cstring>
#include <iomanip>

struct Node { char* key; Node *prev, *next; };
struct List { Node *head = nullptr, *tail = nullptr; };
struct Change {
    bool remove = false;
    char* key = nullptr;
    ~Change() { delete[] key; }
};
void link(List& list, Node* prev, Node* next) {
    (prev ? prev->next : list.head) = next;
    (next ? next->prev : list.tail) = prev;
}
void insertBefore(List& list, Node* next, char*& key) {
    Node* prev = next ? next->prev : list.tail;
    Node* node = new Node{key, prev, next};
    key = nullptr; // Рядок тепер належить вузлу.
    link(list, prev, node);
    link(list, node, next);
}
void removeNode(List& list, Node* node) {
    link(list, node->prev, node->next);
    delete[] node->key;
    delete node;
}
void printList(const List& list) {
    std::cout << '\n';
    if (!list.head) std::cout << "Список порожній.\n";
    int position = 0;
    for (const Node* node = list.head; node; node = node->next)
        std::cout << std::setw(3) << ++position << ") " << node->key << '\n';
}
void destroyList(List& list) { while (list.head) removeNode(list, list.head); 
}
bool readNumber(const char* prompt, int min, int max, int& value) {
    while (std::cout << prompt) {
        bool valid = static_cast<bool>(std::cin >> value);
        if (std::cin.bad() || (!valid && std::cin.eof())) return false;
        if (!valid) std::cin.clear();
        for (char ch; std::cin.get(ch) && ch != '\n';)
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\v' && ch != '\f') valid = false;
        if (valid && value >= min && value <= max) return true;
        std::cout << "Введіть ціле число від " << min << " до " << max << ".\n";
    }
    return false;
}
bool readKey(char*& key) {
    std::cout << "Ключ: ";
    decltype(sizeof(char)) length = 0, capacity = 16;
    key = new char[capacity];
    for (char ch; std::cin.get(ch) && ch != '\n';) {
        if (length + 1 == capacity) {
            if (capacity > static_cast<decltype(capacity)>(-1) / 2) return false;
            capacity *= 2;
            char* expanded = new char[capacity];
            std::memcpy(expanded, key, length);
            delete[] key;
            key = expanded;
        }
        key[length++] = ch;
    }
    if (length && key[length - 1] == '\r') --length;
    key[length] = '\0';
    return !std::cin.bad() && (std::cin || length > 0) && !std::memchr(key, '\0', length);
}
bool createList(List& list, int& size) {
    if (!readNumber("Початкова кількість елементів: ", 0, static_cast<int>(~0u >> 1), size)) return false;
    Change entry;
    for (int i = 0; i < size; ++i) {
        if (!readKey(entry.key)) return false;
        insertBefore(list, nullptr, entry.key);
    }
    return true;
}
void modifyList(List& list, Change* changes, int size, int k) {
    int position;
    for (int i = 0; i < k;) {
        if (!readNumber("Початкова позиція для видалення: ", 1, size, position)) return;
        bool& marked = changes[position - 1].remove;
        if (marked) std::cout << "Цю позицію вже введено.\n";
        else { marked = true; ++i; }
    }
    // Йдемо від кінця, тому номери ще не видалених вузлів зберігаються.
    Node* node = list.tail;
    for (int i = size - 1; i >= 0; --i) {
        Node* prev = node->prev;
        if (changes[i].remove) { removeNode(list, node); printList(list); }
        node = prev;
    }
    for (int i = 0; i < k;) {
        if (!readNumber("Кінцева позиція для вставки: ", 1, size, position)) return;
        char*& key = changes[position - 1].key;
        if (key) std::cout << "Цю позицію вже введено.\n";
        else if (readKey(key)) ++i;
        else return;
    }
    // На позначеній позиції вставляємо ключ, на решті залишаємо старий вузол.
    node = list.head;
    for (int i = 0; i < size; ++i) {
        if (changes[i].key) { insertBefore(list, node, changes[i].key); printList(list); }
        else node = node->next;
    }
}
int main() {
    List list;
    Change* changes = nullptr;
    int size, k;
    try {
        if (createList(list, size)) {
            printList(list);
            if (readNumber("Кількість видалень та вставок K: ", 0, size, k) && k > 0) {
                changes = new Change[size];
                modifyList(list, changes, size, k);
            }
        }
    } catch (...) { std::cerr << "Помилка під час виконання програми.\n"; }
    delete[] changes;
    destroyList(list);
}