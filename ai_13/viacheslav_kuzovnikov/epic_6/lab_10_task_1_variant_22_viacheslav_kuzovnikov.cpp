/*
Лабораторна робота №10
Кузовніков В'ячеслав
ШІ-13
Варіант 22
*/

#include <iostream>
#include <cstring>

using namespace std;

// Вузол двонаправленого списку
struct Node {
    char* pc;
    Node* next;
    Node* prev;
};

// Структура для керування списком
struct DblLinkedList {
    size_t size;
    Node* head;
    Node* tail;
};

// Виділення пам'яті під копію рядка
char* copyString(const char* str) {
    char* copy = new char[strlen(str) + 1];
    strcpy(copy, str);
    return copy;
}

// Створення порожнього списку
DblLinkedList* createDblLinkedList() {
    DblLinkedList* tmp = new DblLinkedList;
    tmp->size = 0;
    tmp->head = tmp->tail = nullptr;
    return tmp;
}

// Додавання елемента в кінець списку
void pushBack(DblLinkedList* list, const char* value) {
    Node* tmp = new Node;
    tmp->pc = copyString(value);
    tmp->next = nullptr;
    tmp->prev = list->tail;

    if (list->tail != nullptr) {
        list->tail->next = tmp;
    }
    list->tail = tmp;

    if (list->head == nullptr) {
        list->head = tmp;
    }
    list->size++;
}

// Друк списку
void listPrint(DblLinkedList* list) {
    if (list == nullptr || list->head == nullptr) {
        cout << "Список порожній!\n";
        return;
    }
    Node* p = list->head;
    while (p != nullptr) {
        cout << "[" << p->pc << "] ";
        p = p->next;
    }
    cout << "\n";
}

// Пошук вузла за ключем
Node* findByKey(DblLinkedList* list, const char* key) {
    Node* p = list->head;
    while (p != nullptr) {
        if (strcmp(p->pc, key) == 0) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

// Знищення елемента із заданим ключем
bool deleteByKey(DblLinkedList* list, const char* key) {
    Node* target = findByKey(list, key);
    if (target == nullptr) {
        return false;
    }

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        list->head = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        list->tail = target->prev;
    }

    delete[] target->pc;
    delete target;
    list->size--;
    return true;
}

// Додавання K елементів перед елементом із заданим ключем
bool insertKBeforeKey(DblLinkedList* list, const char* key, int k) {
    Node* target = findByKey(list, key);
    if (target == nullptr) {
        return false;
    }

    char buffer[100];
    for (int i = 0; i < k; i++) {
        cout << "Введіть рядок для нового елемента #" << i + 1 << ": ";
        cin >> buffer;

        Node* ins = new Node;
        ins->pc = copyString(buffer);
        ins->next = target;
        ins->prev = target->prev;

        if (target->prev != nullptr) {
            target->prev->next = ins;
        } else {
            list->head = ins;
        }
        target->prev = ins;
        list->size++;
    }
    return true;
}

// Повне знищення списку
void deleteDblLinkedList(DblLinkedList*& list) {
    if (list == nullptr) return;
    Node* tmp = list->head;
    Node* next = nullptr;

    while (tmp != nullptr) {
        next = tmp->next;
        delete[] tmp->pc;
        delete tmp;
        tmp = next;
    }
    delete list;
    list = nullptr;
}

int main() {
    DblLinkedList* list = createDblLinkedList();
    int n, k;
    char buffer[100], key[100];

    listPrint(list);

    cout << "Введіть початкову кількість елементів списку: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Елемент " << i + 1 << ": ";
        cin >> buffer;
        pushBack(list, buffer);
    }

    cout << "Сформований список: " << endl;
    listPrint(list);

    // Видалення елемента за ключем
    cout << "Введіть ключ елемента для видалення: ";
    cin >> key;
    if (deleteByKey(list, key)) {
        cout << "Список після видалення \"" << key << "\":\n";
        listPrint(list);
    } else {
        cout << "Елемент із ключем \"" << key << "\" не знайдено.\n";
    }

    // Додавання K елементів перед ключем
    cout << "Введіть ключ елемента, перед яким додати нові: ";
    cin >> key;
    cout << "Скільки елементів (K) додати? ";
    cin >> k;

    if (k > 0) {
        if (insertKBeforeKey(list, key, k)) {
            cout << "Список після додавання " << k << " елементів перед \"" << key << "\":\n";
            listPrint(list);
        } else {
            cout << "Елемент із ключем \"" << key << "\" не знайдено.\n";
        }
    }

    // Знищення списку
    deleteDblLinkedList(list);
    cout << "Список знищено. Перевірка: " << endl;
    listPrint(list);

    return 0;
}