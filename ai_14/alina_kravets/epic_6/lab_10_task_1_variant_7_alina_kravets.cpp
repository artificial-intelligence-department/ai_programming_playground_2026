/*Лабораторна №10 варіант №7
ШІ-14
Кравець Аліна*/
#include <iostream>

using namespace std;

struct DNode
{
    int key;
    DNode *prev, *next;
};

struct DList
{
    DNode *head = nullptr, *tail = nullptr;
};

DList createList(int keys[], int n)
{
    DList l;
    for (int i = 0; i < n; i++)
    {
        DNode *newNode = new DNode {keys[i], l.tail, nullptr};
        if (l.tail) l.tail->next = newNode;
        else l.head = newNode;
        l.tail = newNode;
    }
    return l;
}

void printList(const DList &l)
{
    if (l.head == nullptr) cout << "Список порожній" << endl;
    else
    {
        DNode *p = l.head;
        while (p != nullptr)
        {
            cout << p->key << " ";
            p = p->next;
        }
        cout << endl;
    } 
}

void deleteFirst(DList &l)
{
    if (l.head == nullptr) cout << "Список порожній" << endl;
    else
    {
        DNode *t = l.head;
        t->next->prev = nullptr;
        l.head = t->next;
        delete t;
    }
}

void addLast(DList &l, int key)
{
    DNode *newNode = new DNode {key, l.tail, nullptr};
    if (l.tail) l.tail->next = newNode;
    else l.head = newNode;
    l.tail = newNode;
}

void deleteList(DList &l)
{
    while (l.head)
    {
        DNode *t = l.head;
        l.head = l.head->next;
        delete t;
    }
}

int main()
{
    int n = 0;
    int key = 0;

    cout << "Введіть кількість елементів списку: ";
    cin >> n;

    int *keys = new int[n];
    cout << "Введіть елементи списку: ";
    for (int i = 0; i < n; i++)
    {
        cin >> keys[i];
    }

    cout << "Введіть елемент, який хочете додати: ";
    cin >> key;

    DList l = createList(keys, n);
    cout << "Список без змін: ";
    printList(l);
    
    deleteFirst(l);
    cout << "Список після видалення першого елементу: ";
    printList(l);

    addLast(l, key);
    cout << "Список після додавання останнього елементу: ";
    printList(l);

    deleteList(l);

    delete[] keys;
    keys = nullptr;

    return 0;
}