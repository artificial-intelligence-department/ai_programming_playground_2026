#include <iostream>

using namespace std;

// Структура вузла двонаправленого списку
struct Node {
    int key;
    Node* next;
    Node* prev;
};

// Структура для зберігання самого списку
struct DblLinkedList {
    Node* head;
    Node* tail;
    int size;
};

// 1. Створення порожнього списку
DblLinkedList* createList() {
    DblLinkedList* list = new DblLinkedList;
    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    return list;
}

// 2. Додавання елемента в початок списку
void pushFront(DblLinkedList* list, int value) {
    Node* newNode = new Node;
    newNode->key = value;
    newNode->prev = nullptr;
    newNode->next = list->head;

    if (list->head != nullptr) {
        list->head->prev = newNode;
    } else {
        // Якщо список був порожній, новий елемент стає і хвостом
        list->tail = newNode;
    }

    list->head = newNode;
    list->size++;
}

// Допоміжна функція для додавання в кінець (щоб зручно заповнювати початковий список)
void pushBack(DblLinkedList* list, int value) {
    Node* newNode = new Node;
    newNode->key = value;
    newNode->next = nullptr;
    newNode->prev = list->tail;

    if (list->tail != nullptr) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;
    }

    list->tail = newNode;
    list->size++;
}

// 3. Знищення елемента за заданим номером (нумерація з 1)
bool deleteByPosition(DblLinkedList* list, int pos) {
    if (list->head == nullptr) {
        cout << "Список порожній, видалення неможливе!\n";
        return false;
    }
    if (pos < 1 || pos > list->size) {
        cout << "Некоректний номер! Доступні номери: від 1 до " << list->size << ".\n";
        return false;
    }

    Node* current = list->head;
    for (int i = 1; i < pos; i++) {
        current = current->next;
    }

    // Переприв'язуємо сусідні вузли
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        list->head = current->next; // Видаляли перший елемент
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        list->tail = current->prev; // Видаляли останній елемент
    }

    cout << "Видалено елемент №" << pos << " зі значенням: " << current->key << "\n";
    delete current;
    list->size--;
    return true;
}

// 4. Друк списку
void printList(DblLinkedList* list) {
    if (list == nullptr || list->head == nullptr) {
        cout << "Список порожній!\n";
        return;
    }

    Node* current = list->head;
    cout << "Список (" << list->size << " ел.): ";
    while (current != nullptr) {
        cout << current->key;
        if (current->next != nullptr) {
            cout << " <-> ";
        }
        current = current->next;
    }
    cout << "\n";
}

// 5. Знищення всього списку (очищення пам'яті)
void deleteList(DblLinkedList*& list) {
    if (list == nullptr) return;

    Node* current = list->head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    delete list;
    list = nullptr;
    cout << "Пам'ять очищено, список повністю знищено.\n";
}

int main() {
    // 1. Створення списку
    DblLinkedList* list = createList();
    printList(list); // Перевірка виводу порожнього списку

    // Заповнення початкового списку
    int n;
    cout << "Введіть кількість елементів для створення списку: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int val;
        cout << "Елемент " << i + 1 << ": ";
        cin >> val;
        pushBack(list, val);
    }

    cout << "\nПочатковий стан:\n";
    printList(list);

    // 2. Видалення елемента за номером
    int pos;
    cout << "\nВведіть номер елемента для видалення (1.." << list->size << "): ";
    cin >> pos;
    deleteByPosition(list, pos);
    printList(list);

    // 3. Додавання елемента в початок списку
    int newVal;
    cout << "\nВведіть значення для додавання в початок списку: ";
    cin >> newVal;
    pushFront(list, newVal);
    printList(list);

    // 4. Знищення списку
    cout << "\n";
    deleteList(list);

    return 0;
}