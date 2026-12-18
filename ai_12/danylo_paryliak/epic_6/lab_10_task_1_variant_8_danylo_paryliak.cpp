#include <iostream>

using namespace std;

// Вузол двонаправленого списку
struct Node {
    int key;
    Node* next;
    Node* prev;
};

// Структура самого списку (зберігає початок, кінець і розмір)
struct DoublyLinkedList {
    Node* head;
    Node* tail;
    int size;
};

// 1. Створення порожнього списку
DoublyLinkedList* createList() {
    DoublyLinkedList* list = new DoublyLinkedList;
    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    return list;
}

// Допоміжна функція: додавання одного елемента в кінець (для формування початкового списку)
void pushBack(DoublyLinkedList* list, int value) {
    Node* newNode = new Node;
    newNode->key = value;
    newNode->next = nullptr;
    newNode->prev = list->tail;

    if (list->tail != nullptr) {
        list->tail->next = newNode;
    } else {
        list->head = newNode; // якщо список був порожнім
    }

    list->tail = newNode;
    list->size++;
}

// Допоміжна функція: додавання одного елемента в початок списку
void pushFront(DoublyLinkedList* list, int value) {
    Node* newNode = new Node;
    newNode->key = value;
    newNode->prev = nullptr;
    newNode->next = list->head;

    if (list->head != nullptr) {
        list->head->prev = newNode;
    } else {
        list->tail = newNode; // якщо список був порожнім
    }

    list->head = newNode;
    list->size++;
}

// 2. Друк списку (з перевіркою на порожність)
void printList(const DoublyLinkedList* list) {
    if (list == nullptr || list->head == nullptr) {
        cout << "Список порожній!\n";
        return;
    }

    Node* current = list->head;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << '\n';
}

// 3. Знищення елемента ПІСЛЯ елемента із заданим номером (нумерація з 1)
void deleteAfterPosition(DoublyLinkedList* list, int position) {
    if (list == nullptr || list->head == nullptr) {
        cout << "Список порожній, видаляти нічого.\n";
        return;
    }

    if (position < 1 || position >= list->size) {
        cout << "Помилка: після елемента №" << position << " немає елемента для видалення.\n";
        return;
    }

    // Знаходимо вузол із заданим номером position
    Node* target = list->head;
    for (int i = 1; i < position; i++) {
        target = target->next;
    }

    // Вузол, який треба видалити (наступний після target)
    Node* toDelete = target->next;

    // Перев'язуємо вказівники в обхід toDelete
    target->next = toDelete->next;
    if (toDelete->next != nullptr) {
        toDelete->next->prev = target;
    } else {
        // Якщо видалили останній елемент, оновлюємо tail
        list->tail = target;
    }

    delete toDelete;
    list->size--;
}

// 4. Додавання K елементів у початок списку
void addKToFront(DoublyLinkedList* list, int k) {
    for (int i = 1; i <= k; i++) {
        int value;
        cout << "Введіть значення " << i << "-го нового елемента: ";
        cin >> value;
        pushFront(list, value);
    }
}

// 5. Повне знищення списку
void destroyList(DoublyLinkedList*& list) {
    if (list == nullptr) return;

    Node* current = list->head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    delete list;
    list = nullptr;
}

int main() {
    // 1. Створення та заповнення початкового списку
    DoublyLinkedList* list = createList();
    printList(list); // перевірка виводу порожнього списку

    int n;
    cout << "Введіть початкову кількість елементів списку: ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        int val;
        cout << "Елемент #" << i << ": ";
        cin >> val;
        pushBack(list, val);
    }

    cout << "\nСформований список:\n";
    printList(list);

    // 2. Видалення елемента ПІСЛЯ заданого номера
    int pos;
    cout << "\nВведіть номер елемента (від 1 до " << list->size << "), ПІСЛЯ якого треба видалити елемент: ";
    cin >> pos;

    deleteAfterPosition(list, pos);
    cout << "Список після видалення:\n";
    printList(list);

    // 3. Додавання K елементів у початок списку
    int k;
    cout << "\nСкільки елементів (K) додати у початок списку? ";
    cin >> k;

    addKToFront(list, k);
    cout << "Список після додавання K елементів у початок:\n";
    printList(list);

    // 4. Знищення всього списку
    destroyList(list);
    cout << "\nПісля знищення списку:\n";
    printList(list);

    return 0;
}