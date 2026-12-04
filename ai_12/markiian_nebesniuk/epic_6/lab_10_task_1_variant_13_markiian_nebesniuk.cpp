#include <iostream>
#include <cstring>

using namespace std;

// Вузол двонаправленого списку з ключовим полем типу char*
struct Node {
    char *key;
    Node *prev;
    Node *next;
};

// Обгортка для списку: тримає початок, кінець і поточний розмір
struct DblList {
    Node *head;
    Node *tail;
    int size;
};

// Створення порожнього списку
DblList createList() {
    DblList list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    return list;
}

// Створення нового вузла з копією рядка str
Node *makeNode(const char *str) {
    Node *node = new Node;
    node->key = new char[strlen(str) + 1];
    strcpy(node->key, str);
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

// Додавання елемента в кінець списку
void pushBack(DblList &list, const char *str) {
    Node *node = makeNode(str);
    node->prev = list.tail;

    if (list.tail != nullptr) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
}

// Друк списку з перевіркою на порожній список
void printList(const DblList &list) {
    if (list.head == nullptr) {
        cout << "Список порожній!\n";
        return;
    }
    for (Node *cur = list.head; cur != nullptr; cur = cur->next) {
        cout << cur->key;
        if (cur->next != nullptr) cout << " <-> ";
    }
    cout << "  (усього: " << list.size << ")\n";
}

// Знищення K перших елементів списку
void removeFirstK(DblList &list, int k) {
    if (k <= 0) return;

    int removed = 0;
    while (list.head != nullptr && removed < k) {
        Node *old = list.head;
        list.head = old->next;

        if (list.head != nullptr) {
            list.head->prev = nullptr;
        } else {
            list.tail = nullptr;
        }

        delete[] old->key;
        delete old;
        list.size--;
        removed++;
    }
}

// Додавання елемента після першого елемента, що починається з символу ch
bool insertAfterChar(DblList &list, char ch, const char *newStr) {
    Node *cur = list.head;
    while (cur != nullptr) {
        if (cur->key[0] == ch) {
            Node *node = makeNode(newStr);
            node->prev = cur;
            node->next = cur->next;

            if (cur->next != nullptr) {
                cur->next->prev = node;
            } else {
                list.tail = node;
            }
            cur->next = node;
            list.size++;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

// Повне знищення списку і звільнення всієї пам'яті
void destroyList(DblList &list) {
    while (list.head != nullptr) {
        Node *old = list.head;
        list.head = old->next;
        delete[] old->key;
        delete old;
    }
    list.tail = nullptr;
    list.size = 0;
}

int main() {
    DblList list = createList();

    int n;
    cout << "Введіть кількість елементів списку: ";
    cin >> n;

    char buf[128];
    for (int i = 0; i < n; i++) {
        cout << "Елемент " << (i + 1) << ": ";
        cin >> buf;
        pushBack(list, buf);
    }

    cout << "\nПочатковий список:\n";
    printList(list);

    int k;
    cout << "\nСкільки перших елементів (K) знищити? ";
    cin >> k;
    removeFirstK(list, k);

    cout << "Список після знищення " << k << " перших елементів:\n";
    printList(list);

    char target;
    cout << "\nВведіть початковий символ елемента, після якого додати новий: ";
    cin >> target;
    cout << "Введіть рядок нового елемента: ";
    cin >> buf;

    if (insertAfterChar(list, target, buf)) {
        cout << "Список після додавання:\n";
        printList(list);
    } else {
        cout << "Елемент, що починається з '" << target << "', не знайдено.\n";
    }

    // Знищення списку в кінці програми
    destroyList(list);
    cout << "\nПісля знищення списку:\n";
    printList(list);

    return 0;
}