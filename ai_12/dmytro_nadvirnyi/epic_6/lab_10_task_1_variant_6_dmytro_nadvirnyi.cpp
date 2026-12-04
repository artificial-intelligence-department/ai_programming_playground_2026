#include <iostream>

using namespace std;

// Вузол двозв'язного списку
struct Node {
    int key;         // Інформаційне поле (ключ)
    Node *prev;      // Вказівник на попередній елемент
    Node *next;      // Вказівник на наступний елемент

    Node(int value) : key(value), prev(nullptr), next(nullptr) {}
};

// Структура для керування двозв'язним списком
struct DoublyLinkedList {
    Node *head;      // Вказівник на перший елемент (голову)
    Node *tail;      // Вказівник на останній елемент (хвіст)
    int size;        // Поточна кількість елементів у списку
};

// Ініціалізація порожнього списку
void initList(DoublyLinkedList &list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Додавання нового елемента в кінець списку
void pushBack(DoublyLinkedList &list, int value) {
    Node *newNode = new Node(value);
    newNode->prev = list.tail;

    if (list.tail != nullptr) {
        list.tail->next = newNode;
    } else {
        list.head = newNode; // Якщо список був порожнім
    }

    list.tail = newNode;
    list.size++;
}

// Додавання нового елемента на початок списку
void pushFront(DoublyLinkedList &list, int value) {
    Node *newNode = new Node(value);
    newNode->next = list.head;

    if (list.head != nullptr) {
        list.head->prev = newNode;
    } else {
        list.tail = newNode; // Якщо список був порожнім
    }

    list.head = newNode;
    list.size++;
}

// Знищення (видалення) елемента за його порядковим номером (нумерація з 1)
void deleteByPosition(DoublyLinkedList &list, int position) {
    if (position < 1 || position > list.size) {
        cout << "Помилка: немає елемента з номером " << position << endl;
        return;
    }

    // Пошук потрібного вузла за номером
    Node *curr = list.head;
    for (int i = 1; i < position; i++) {
        curr = curr->next;
    }

    // Перев'язка сусідніх вузлів в обхід curr
    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    } else {
        list.head = curr->next; // Видалявся перший елемент
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    } else {
        list.tail = curr->prev; // Видалявся останній елемент
    }

    delete curr;
    list.size--;
}

// Друк списку від початку до кінця
void printList(const DoublyLinkedList &list) {
    if (list.head == nullptr) {
        cout << "Список порожній!" << endl;
        return;
    }

    Node *curr = list.head;
    while (curr != nullptr) {
        cout << curr->key;
        if (curr->next != nullptr) {
            cout << " ";
        }
        curr = curr->next;
    }
    cout << endl;
}

// Знищення списку та звільнення всієї виділеної динамічної пам'яті
void destroyList(DoublyLinkedList &list) {
    Node *curr = list.head;
    while (curr != nullptr) {
        Node *nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main() {
    DoublyLinkedList list;
    initList(list);

    int count = 0;
    cout << "Введіть кількість елементів для початкового списку: ";
    cin >> count;

    if (count > 0) {
        cout << "Введіть " << count << " цілих чисел через пробіл: ";
        for (int i = 0; i < count; i++) {
            int value;
            cin >> value;
            pushBack(list, value);
        }
    }

    cout << "\n1. Початковий список: ";
    printList(list);

    // Знищення елемента за заданим номером
    int targetPosition;
    cout << "\nВведіть номер елемента для видалення (починаючи з 1): ";
    cin >> targetPosition;
    deleteByPosition(list, targetPosition);

    cout << "2. Список після видалення: ";
    printList(list);

    // Додавання елемента на початок
    int newElement;
    cout << "\nВведіть ключ для додавання на початок списку: ";
    cin >> newElement;
    pushFront(list, newElement);

    cout << "3. Список після додавання: ";
    printList(list);

    // Звільнення всієї пам'яті перед виходом
    destroyList(list);

    return 0;
}