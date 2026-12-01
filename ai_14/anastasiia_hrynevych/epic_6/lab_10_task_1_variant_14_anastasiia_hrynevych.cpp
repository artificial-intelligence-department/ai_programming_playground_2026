#include <iostream>
#include<string.h>

using namespace std;

//структура-вузол
struct Node {
char* pc;
Node *next;
Node *prev;
};

//зберігає розмір і вказівники на перший і останній елементи
struct DblLinkedList {
size_t size;
Node *head;
Node *tail;
};

//створює екземпляр структури DblLinkedList...створює список
DblLinkedList* createDblLinkedList() {
    DblLinkedList* tmp = new DblLinkedList;
    tmp->size = 0;
    tmp->head = tmp->tail = nullptr;
    return tmp;
}

// допоміжна функція для копіювання рядка у динамічну пам'ять
char* copyString(const char* source) {
    char* dest = new char[strlen(source) + 1];
    strcpy(dest, source);
    return dest;
} 

//видаляє список
void deleteDblLinkedList(DblLinkedList** list) {
    if (*list == nullptr) return;
    Node* tmp = (*list)->head;
    Node* next = nullptr;
    while (tmp) {
        next = tmp->next;
        delete[] tmp->pc;
        delete tmp;
        tmp = next;
    }
    delete *list;
    *list = nullptr;
}

//додаємо елемент в початок списку
void pushFront(DblLinkedList* list, const char* data) {
    Node* tmp = new Node;
    tmp->pc = copyString(data);
    tmp->next = list->head;
    tmp->prev = nullptr;

    if (list->head) {
        list->head->prev = tmp;
    }
    list->head = tmp;

    if (list->tail == nullptr) {
        list->tail = tmp;
    }
    list->size++;
}

// додавання елемента в кінець списку
void pushBack(DblLinkedList* list, const char* value) {
    Node* tmp = new Node;
    tmp->pc = copyString(value);
    tmp->next = nullptr;
    tmp->prev = list->tail;

    if (list->tail) {
        list->tail->next = tmp;
    }
    list->tail = tmp;

    if (list->head == nullptr) {
        list->head = tmp;
    }
    list->size++;
}

//отримання n-го елемента
Node* getNth(DblLinkedList* list, size_t index) {
    Node* tmp = list->head;
    size_t i = 0;
    while (tmp && i < index) {
        tmp = tmp->next;
        i++;
    }
    return tmp;
}

// видалення елемента за вказаним номером
bool deleteNth(DblLinkedList* list, size_t index) {
    Node* elm = getNth(list, index);
    if (elm == nullptr) {
        return false;
    }

    if (elm->prev) {
        elm->prev->next = elm->next;
    }
    if (elm->next) {
        elm->next->prev = elm->prev;
    }

    if (!elm->prev) {
        list->head = elm->next;
    }
    if (!elm->next) {
        list->tail = elm->prev;
    }

    delete[] elm->pc; 
    delete elm;       
    list->size--;
    return true;
}

// додавання елемента за вказаним номером (індексом index)
// (index == 0 -> вставка на початок; index == list->size -> вставка в кінець)
bool insertAt(DblLinkedList* list, size_t index, const char* value) {
    if (index > list->size) {
        return false; // Некоректний номер
    }
    if (index == 0) {
        pushFront(list, value);
        return true;
    }
    if (index == list->size) {
        pushBack(list, value);
        return true;
    }

    // вставка всередину списку перед елементом із позицією index
    Node* elm = getNth(list, index);
    Node* ins = new Node;
    ins->pc = copyString(value);

    ins->prev = elm->prev;
    ins->next = elm;
    elm->prev->next = ins;
    elm->prev = ins;

    list->size++;
    return true;
}

//друк списку
void listprint(DblLinkedList* list) {
    if (list == nullptr || list->head == nullptr) {
        cout << "Список порожнiй!!!" << endl;
        return;
    }
    Node* p = list->head;
    size_t idx = 0;
    while (p != nullptr) {
        cout << "[" << idx << "]: " << p->pc << "  ";
        p = p->next;
        idx++;
    }
    cout << endl;
}


int main() {
    // 1. створення списку
    DblLinkedList* list = createDblLinkedList();
    cout << "Початковий стан списку: ";
    listprint(list);

    int n;
    cout << "\nВведiть початкову кiлькiсть елементiв списку: ";
    cin >> n;

    char buffer[256];
    for (int i = 0; i < n; i++) {
        cout << "Елемент [" << i << "]: ";
        cin >> buffer;
        pushBack(list, buffer);
    }

    cout << "\nСформований список:\n";
    listprint(list);

    // 2. знищення K елементів із зазначеними номерами
    int kDel;
    cout << "\nСкiльки елементiв потрiбно знищити (K)? ";
    cin >> kDel;

    for (int i = 0; i < kDel; i++) {
        if (list->size == 0) {
            cout << "Список вже порожнiй, видаляти бiльше нiчого.\n";
            break;
        }
        size_t delIndex;
        cout << "Введiть номер (iндекс вiд 0 до " << list->size - 1 << ") елемента для видалення: ";
        cin >> delIndex;

        if (deleteNth(list, delIndex)) {
            cout << "Список пiсля видалення:\n";
            listprint(list);
        } else {
            cout << "Помилка: некоректний номер! Спробуйте ще раз.\n";
            i--; // повторюємо спробу 
        }
    }

    // 3. додавання K елементів із зазначеними номерами
    int kAdd;
    cout << "\nСкiльки елементiв потрiбно додати (K)? ";
    cin >> kAdd;

    for (int i = 0; i < kAdd; i++) {
        size_t addIndex;
        cout << "Введiть номер позицiї (вiд 0 до " << list->size << ") для вставки: ";
        cin >> addIndex;
        cout << "Введiть рядок (значення елемента): ";
        cin >> buffer;

        if (insertAt(list, addIndex, buffer)) {
            cout << "Список пiсля додавання:\n";
            listprint(list);
        } else {
            cout << "Помилка: некоректний номер позицiї! Спробуйте ще раз.\n";
            i--; // повторюємо
        }
    }

    // 4. повне знищення списку та очищення пам'яті
    deleteDblLinkedList(&list);
    cout << "\nПiсля повного знищення списку: ";
    listprint(list);

    return 0;
}
   