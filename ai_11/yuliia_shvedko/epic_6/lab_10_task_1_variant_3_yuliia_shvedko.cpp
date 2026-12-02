#include <iostream>
using namespace std;

struct Node{
    int key;
    Node *next;
};

void push(Node *&head, int key)
{
    Node *n = new Node;
    n->key = key;
    if(head == nullptr)
    head = n;
    else
    {
        Node *p = head;
        while(p->next)
        p = p->next;
        p->next = n;
    }
}

void printList(Node *head)
{
    Node *p = head;
    if(p == nullptr)
    {
        cout << "Список порожній." << endl;
        return;
    }
    while(p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void remove(Node *&head, int n, int m)
{
    Node *p = head;
    Node *prev = nullptr;
    for(int i = 1; i < n; i++)
    {
        prev = p;
        p = p->next;
    }
    for(int i = 0; i < m; i++)
    {
        Node *t = p;
        p = p->next;
        delete t;
        if(!p)
        break;
    }
    if(prev)
    prev->next = p;
    else
    head = p;
}

void insert(Node *&head, int key, int d)
{
    Node *p = head;
    Node *prev = nullptr;
    if(p == nullptr)
    {
        cout << "Cписок порожній!" << endl;
        return;
    }
    bool q = false;
    while(p)
    {
        if(p->key == key)
        {
            q = true;
            break;
        }
        prev = p;
        p = p->next;
    }
    if(!q)
    {
        cout << "Елемент з ключем " << key << " не знайдено." << endl;
        return;
    }
    else
    {
        Node *e = new Node;
        e->key = d;
        e->next = p;
        if(prev)
        prev->next = e;
        else
        head = e;
    }
}

void removeList(Node *&head)
{
    while(head)
    {
        Node *t = head;
        head = head->next;
        delete t; 
    }
}

int main()
{
    Node *head = nullptr;
    cout << "Введіть кількість елементів списку: ";
    int n;
    cin >> n;
    if(n < 1 || cin.fail())
    {
        cout << "Введено некоректну кількість елементів!" << endl;
        return 0;
    }
    for(int i = 0; i < n; i++)
    {
        cout << "Введіть ключ елементу №" << i + 1 << ": ";
        int a;
        cin >> a;
        if(cin.fail())
        {
            cout << "Введено некоректне значення!" << endl;
            return 0;
        }
        push(head, a); 
    }
    cout << "Початковий список:" << endl;
    printList(head);
    cout << "Введіть номер елемента з якого почати видалення та скільки елементів потрібно видалити: ";
    int k, m;
    cin >> k >> m;
    if(cin.fail() || k > n || k < 1 || m < 1)
    {
        cout << "Введено некоректне значення!" << endl;
        return 0;
    }
    remove(head, k, m);
    printList(head);

    cout << "Введіть ключ елемента перед яким хочете вставити новий елемент: ";
    int key;
    cin >> key;
    cout << "Введіть ключ нового елемента: ";
    int d;
    cin >> d;
    if(cin.fail())
    {
        cout << "Введено некоректне значення!" << endl;
        return 0;
    }
    insert(head, key, d);
    printList(head);

    removeList(head);

    return 0;
}