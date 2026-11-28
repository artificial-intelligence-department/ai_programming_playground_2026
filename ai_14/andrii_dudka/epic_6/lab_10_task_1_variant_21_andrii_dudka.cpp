#include <iostream>
#include <cstring>

using namespace std;

const int MAX_LEN = 100;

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

char* copyString(const char* source) {
    char* result = new char[strlen(source) + 1];
    strcpy(result, source);
    return result;
}

Node* createNode(const char* key) {
    Node* node = new Node;
    node->key = copyString(key);
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

DoublyLinkedList* createList() {
    DoublyLinkedList* list = new DoublyLinkedList;
    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    return list;
}

void pushFront(DoublyLinkedList* list, const char* key) {
    Node* node = createNode(key);
    node->next = list->head;
    if (list->head != nullptr) {
        list->head->prev = node;
    } else {
        list->tail = node;
    }
    list->head = node;
    list->size++;
}

void pushBack(DoublyLinkedList* list, const char* key) {
    Node* node = createNode(key);
    node->prev = list->tail;
    if (list->tail != nullptr) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
}

Node* findByKey(DoublyLinkedList* list, const char* key) {
    Node* current = list->head;
    while (current != nullptr) {
        if (strcmp(current->key, key) == 0) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void removeNode(DoublyLinkedList* list, Node* node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        list->head = node->next;
    }

    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        list->tail = node->prev;
    }

    delete[] node->key;
    delete node;
    list->size--;
}

int removeAroundKey(DoublyLinkedList* list, const char* key) {
    Node* target = findByKey(list, key);
    if (target == nullptr) {
        return -1;
    }

    int removed = 0;
    if (target->prev != nullptr) {
        removeNode(list, target->prev);
        removed++;
    }
    if (target->next != nullptr) {
        removeNode(list, target->next);
        removed++;
    }
    return removed;
}

void printList(const DoublyLinkedList* list) {
    if (list->head == nullptr) {
        cout << "Список порожній!" << endl;
        return;
    }

    Node* current = list->head;
    while (current != nullptr) {
        cout << current->key;
        if (current->next != nullptr) cout << " <-> ";
        current = current->next;
    }
    cout << "   (розмір: " << list->size << ")" << endl;
}

void destroyList(DoublyLinkedList*& list) {
    Node* current = list->head;
    while (current != nullptr) {
        Node* next = current->next;
        delete[] current->key;
        delete current;
        current = next;
    }
    delete list;
    list = nullptr;
}

int main() {
    DoublyLinkedList* list = createList();
    char buffer[MAX_LEN];

    cout << "Створено порожній список:" << endl;
    printList(list);

    int n;
    cout << "\nВведіть кількість елементів списку: ";
    cin >> n;
    cout << "Введіть " << n << " рядків (ключів) через пробіл: ";
    for (int i = 0; i < n; i++) {
        cin >> buffer;
        pushBack(list, buffer);
    }
    cout << "Сформований список:" << endl;
    printList(list);

    cout << "\nВведіть ключ, сусідів якого треба знищити: ";
    cin >> buffer;
    int removed = removeAroundKey(list, buffer);
    if (removed == -1) {
        cout << "Елемент з ключем \"" << buffer << "\" не знайдено." << endl;
    } else if (removed == 0) {
        cout << "У елемента \"" << buffer << "\" немає сусідів, знищувати нічого." << endl;
    } else {
        cout << "Знищено елементів: " << removed << endl;
    }
    printList(list);

    int k;
    cout << "\nВведіть K: ";
    cin >> k;

    cout << "Введіть " << k << " рядків для початку списку: ";
    for (int i = 0; i < k; i++) {
        cin >> buffer;
        pushFront(list, buffer);
    }
    cout << "Після додавання на початок:" << endl;
    printList(list);

    cout << "Введіть " << k << " рядків для кінця списку: ";
    for (int i = 0; i < k; i++) {
        cin >> buffer;
        pushBack(list, buffer);
    }
    cout << "Після додавання в кінець:" << endl;
    printList(list);

    destroyList(list);
    cout << "\nСписок знищено." << endl;

    return 0;
}
