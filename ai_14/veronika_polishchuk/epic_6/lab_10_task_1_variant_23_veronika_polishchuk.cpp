// Лабораторна 10 
// Поліщук Вероніка

#include <iostream>
#include <cstring>

using namespace std;

// Структура елемента списку
struct Node
{
    char* key;
    Node* next;
    Node* prev;
};

// Структура двонаправленого списку
struct List
{
    Node* head;
    Node* tail;
};

// Створення порожнього списку
List* createList()
{
    List* list = new List;
    list->head = nullptr;
    list->tail = nullptr;

    return list;
}

// Створення нового елемента
Node* createNode(const char* key)
{
    Node* p = new Node;

    p->key = new char[strlen(key) + 1];
    strcpy(p->key, key);

    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

// Додавання елемента в кінець списку
void pushBack(List* list, const char* key)
{
    Node* p = createNode(key);

    p->prev = list->tail;

    if (list->tail != nullptr)
        list->tail->next = p;
    else
        list->head = p;

    list->tail = p;
}

// Друк списку
void printList(List* list)
{
    if (list->head == nullptr)
    {
        cout << "Список порожній!" << endl;
        return;
    }

    Node* p = list->head;

    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }

    cout << endl;
}

// Пошук елемента за ключем
Node* findKey(List* list, const char* key)
{
    Node* p = list->head;

    while (p != nullptr)
    {
        if (strcmp(p->key, key) == 0)
            return p;

        p = p->next;
    }

    return nullptr;
}

// Видалення елемента із заданим ключем
void deleteKey(List* list, const char* key)
{
    Node* p = findKey(list, key);

    if (p == nullptr)
    {
        cout << "Елемент не знайдено!" << endl;
        return;
    }

    if (p->prev != nullptr)
        p->prev->next = p->next;
    else
        list->head = p->next;

    if (p->next != nullptr)
        p->next->prev = p->prev;
    else
        list->tail = p->prev;

    delete[] p->key;
    delete p;
}

// Додавання K елементів після заданого ключа
void insertAfterKey(List* list, const char* key, int k)
{
    Node* p = findKey(list, key);

    if (p == nullptr)
    {
        cout << "Елемент не знайдено!" << endl;
        return;
    }

    char value[100];

    for (int i = 0; i < k; i++)
    {
        cout << "Введіть новий елемент " << i + 1 << ": ";
        cin.getline(value, 100);

        Node* tmp = createNode(value);

        tmp->prev = p;
        tmp->next = p->next;

        if (p->next != nullptr)
            p->next->prev = tmp;
        else
            list->tail = tmp;

        p->next = tmp;
        p = tmp;
    }
}

// Знищення всього списку
void deleteList(List*& list)
{
    Node* p = list->head;

    while (p != nullptr)
    {
        Node* tmp = p->next;

        delete[] p->key;
        delete p;

        p = tmp;
    }

    delete list;
    list = nullptr;
}

int main()
{
    List* list = createList();

    int n, k;
    char key[100];

    cout << "Введіть кількість елементів списку: ";
    cin >> n;
    cin.ignore(10000, '\n');

    // Заповнення списку
    for (int i = 0; i < n; i++)
    {
        cout << "Введіть елемент " << i + 1 << ": ";
        cin.getline(key, 100);

        pushBack(list, key);
    }

    cout << "\nПочатковий список: ";
    printList(list);

    // Видалення елемента
    cout << "\nВведіть ключ елемента для видалення: ";
    cin.getline(key, 100);

    deleteKey(list, key);

    cout << "Список після видалення: ";
    printList(list);

    // Додавання K елементів
    cout << "\nПісля якого ключа додати елементи: ";
    cin.getline(key, 100);

    cout << "Введіть кількість нових елементів K: ";
    cin >> k;
    cin.ignore(10000, '\n');

    insertAfterKey(list, key, k);

    cout << "Список після додавання: ";
    printList(list);

    // Звільнення пам'яті
    deleteList(list);

    cout << "\nСписок знищено!" << endl;

    return 0;
}