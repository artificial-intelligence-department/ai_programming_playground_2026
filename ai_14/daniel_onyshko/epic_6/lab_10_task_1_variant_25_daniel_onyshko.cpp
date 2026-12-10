// Лабораторна робота №10, варіант 25
#include <iostream>
#include <cstring>
#include <limits>
using namespace std;

// вузол двонаправленого списку
struct Node
{
    char *key;
    Node *next;
    Node *prev;
};

struct DblList
{
    int size;
    Node *head;
    Node *tail;
};

// створення порожнього списку
DblList *createList()
{
    DblList *list = new DblList;
    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    return list;
}

// створюємо вузол, ключ копіюємо в нову пам'ять
Node *createNode(const char *key)
{
    Node *node = new Node;
    node->key = new char[strlen(key) + 1];
    strcpy(node->key, key);
    node->next = NULL;
    node->prev = NULL;
    return node;
}

// додавання елемента в кінець списку
void pushBack(DblList *list, const char *key)
{
    Node *node = createNode(key);
    node->prev = list->tail;
    if (list->tail != NULL)
        list->tail->next = node;
    else
        list->head = node;
    list->tail = node;
    list->size++;
}

// знаходимо елемент за номером (нумерація з 1)
Node *getNth(DblList *list, int number)
{
    Node *p = list->head;
    int i = 1;
    while (p != NULL && i < number)
    {
        p = p->next;
        i++;
    }
    return p;
}

// додавання елемента перед елементом, на який вказує pos
void insertBefore(DblList *list, Node *pos, const char *key)
{
    Node *node = createNode(key);
    node->next = pos;
    node->prev = pos->prev;
    if (pos->prev != NULL)
        pos->prev->next = node;
    else
        list->head = node;
    pos->prev = node;
    list->size++;
}

// знищення елемента із заданим ключем (перший знайдений)
bool deleteByKey(DblList *list, const char *key)
{
    Node *p = list->head;
    while (p != NULL && strcmp(p->key, key) != 0)
        p = p->next;
    if (p == NULL)
        return false;

    if (p->prev != NULL)
        p->prev->next = p->next;
    else
        list->head = p->next;
    if (p->next != NULL)
        p->next->prev = p->prev;
    else
        list->tail = p->prev;

    delete[] p->key;
    delete p;
    list->size--;
    return true;
}

// друк списку, якщо порожній - повідомлення
void printList(DblList *list)
{
    if (list->head == NULL)
    {
        cout << "Список порожній!" << endl;
        return;
    }
    Node *p = list->head;
    while (p != NULL)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// знищення всього списку
void deleteList(DblList *&list)
{
    Node *p = list->head;
    while (p != NULL)
    {
        Node *next = p->next;
        delete[] p->key;
        delete p;
        p = next;
    }
    delete list;
    list = NULL;
}

// безпечне зчитування цілого числа з очищенням стану потоку при помилці
int readInt(const char *prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            return value;
        }
        cout << "Помилка: введіть ціле число!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main()
{
    DblList *list = createList();
    printList(list);

    // формуємо список
    int n = readInt("Скільки елементів у списку: ");
    char word[100];
    for (int i = 0; i < n; i++)
    {
        cout << "Елемент " << i + 1 << ": ";
        cin >> word;
        pushBack(list, word);
    }
    cout << "Список: ";
    printList(list);

    cout << "Введіть ключ елемента, який треба знищити: ";
    cin >> word;
    if (deleteByKey(list, word))
    {
        cout << "Після знищення: ";
        printList(list);
    }
    else
    {
        cout << "Елемента з таким ключем немає." << endl;
    }

    int number = readInt("Введіть номер елемента, перед яким додавати: ");
    Node *pos = getNth(list, number);
    if (pos == NULL)
    {
        cout << "Елемента з таким номером немає." << endl;
    }
    else
    {
        int k = readInt("Скільки елементів додати (К): ");
        for (int i = 0; i < k; i++)
        {
            cout << "Новий елемент " << i + 1 << ": ";
            cin >> word;
            insertBefore(list, pos, word); // кожен новий іде перед pos, тому порядок зберігається
        }
        cout << "Після додавання: ";
        printList(list);
    }

    deleteList(list);
    cout << "Список знищено." << endl;
    return 0;
}