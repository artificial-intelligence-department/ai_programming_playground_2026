/*
 Епік 6 - Лабораторна робота №10, Варіант 15
 Туревич Олександр
 Група ШІ-12
 */

#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};

struct DoublyLinkedList {
    Node* head;
    Node* tail;
    int size;
};

char* copyString(const char* src) {
    int len = strlen(src);
    char* dst = new char[len + 1];
    strcpy(dst, src);
    return dst;
}


DoublyLinkedList createList() {
    DoublyLinkedList list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    return list;
}

// (для заповнення)
void pushBack(DoublyLinkedList& list, const char* value) {
    Node* node = new Node;
    node->key = copyString(value);
    node->prev = list.tail;
    node->next = nullptr;

    if (list.tail != nullptr) {
        list.tail->next = node;
    } else {
        list.head = node;
    }

    list.tail = node;
    list.size++;
}


void printList(const DoublyLinkedList& list) {
    if (list.head == nullptr) {
        cout << "Список порожній." << endl;
        return;
    }

    Node* cur = list.head;
    int index = 1;
    while (cur != nullptr) {
        cout << index << ". " << cur->key << endl;
        cur = cur->next;
        index++;
    }
}

void removeLastK(DoublyLinkedList& list, int k) {
    if (k <= 0) {
        cout << "K має бути більше 0. Нічого не видалено." << endl;
        return;
    }

    if (list.head == nullptr) {
        cout << "Список порожній. Нічого видаляти." << endl;
        return;
    }

    int removed = 0;
    while (removed < k && list.tail != nullptr) {
        Node* tmp = list.tail;
        list.tail = list.tail->prev;

        if (list.tail != nullptr) {
            list.tail->next = nullptr;
        } else {
            list.head = nullptr;
        }

        delete[] tmp->key;
        delete tmp;
        list.size--;
        removed++;
    }

    cout << "Видалено елементів з кінця: " << removed << endl;
}

// 4. Додавання елемента після елемента із заданим ключем
bool insertAfterKey(DoublyLinkedList& list, const char* targetKey, const char* newValue) {
    Node* cur = list.head;
    while (cur != nullptr) {
        if (strcmp(cur->key, targetKey) == 0) {
            Node* node = new Node;
            node->key = copyString(newValue);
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

// 5. Знищення всього списку
void destroyList(DoublyLinkedList& list) {
    Node* cur = list.head;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete[] cur->key;
        delete cur;
        cur = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main() {
    DoublyLinkedList list = createList();

    int n;
    cout << "Введіть кількість елементів списку: ";
    cin >> n;
    cin.ignore(10000, '\n');

    char buffer[256];
    for (int i = 0; i < n; i++) {
        cout << "Елемент " << (i + 1) << ": ";
        cin.getline(buffer, 256);
        pushBack(list, buffer);
    }

    cout << "\nСформований список:" << endl;
    printList(list);

    int k;
    cout << "\nВведіть K (скільки елементів знищити з кінця): ";
    cin >> k;
    cin.ignore(10000, '\n');

    removeLastK(list, k);
    cout << "\nСписок після знищення з кінця:" << endl;
    printList(list);

    char targetKey[256];
    char newValue[256];
    cout << "\nВведіть ключ, після якого додати елемент: ";
    cin.getline(targetKey, 256);
    cout << "Введіть новий елемент: ";
    cin.getline(newValue, 256);

    if (insertAfterKey(list, targetKey, newValue)) {
        cout << "Елемент успішно додано." << endl;
    } else {
        cout << "Елемент із ключем \"" << targetKey << "\" не знайдено." << endl;
    }

    cout << "\nСписок після додавання:" << endl;
    printList(list);

    destroyList(list);
    cout << "\nСписок після знищення:" << endl;
    printList(list);

    return 0;
}
