
#include <iostream>
using namespace std;

struct Node
{
    int value;
    Node *prev;
    Node *next;
};

struct List
{
    Node *head;
    Node *tail;
    int size;
};

void createList(List &list)
{
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

void addBack(List &list, int value)
{
    Node *p = new Node;

    p->value = value;
    p->prev = list.tail;
    p->next = nullptr;

    if (list.tail != nullptr)
    {
        list.tail->next = p;
    }
    else
    {
        list.head = p;
    }

    list.tail = p;
    list.size++;
}

void printList(List &list)
{
    if (list.head == nullptr)
    {
        cout << "Список порожній" << endl;
        return;
    }

    Node *p = list.head;

    while (p != nullptr)
    {
        cout << p->value << " ";
        p = p->next;
    }

    cout << endl;
}
void deleteBefore(List &list, int number, int K)
{
    Node *target = list.head;

    for (int i = 1; i < number; i++)
    {
        target = target->next;
    }

    for (int i = 0; i < K; i++)
    {
        Node *p = target->prev;

        target->prev = p->prev;

        if (p->prev != nullptr)
        {
            p->prev->next = target;
        }
        else
        {
            list.head = target;
        }

        delete p;
        list.size--;
    }
}

void destroyList(List &list)
{
    Node *p = list.head;

    while (p != nullptr)
    {
        Node *next = p->next;
        delete p;
        p = next;
    }

    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main()
{
    List list;
    createList(list);

    int n;
    cout << "Кількість початкових елементів: ";
    cin >> n;

    cout << "Введіть числа: ";

    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        addBack(list, x);
    }

    cout << "Початковий список: ";
    printList(list);

    int number, K;

    cout << "Номер елемента: ";
    cin >> number;

    cout << "Кількість елементів K: ";
    cin >> K;

    if (number < 1 || number > list.size ||
        K < 0 || K > number - 1)
    {
        cout << "Помилка.неправильний номер або K" << endl;
        destroyList(list);
        return 0;
    }

    deleteBefore(list, number, K);

    cout << "Введіть " << K << " нових чисел: ";

    for (int i = 0; i < K; i++)
    {
        int x;
        cin >> x;

        addBack(list, x);

        cout << "Після додавання " << i + 1 << ": ";
        printList(list);
    }

    destroyList(list);

    return 0;
}
