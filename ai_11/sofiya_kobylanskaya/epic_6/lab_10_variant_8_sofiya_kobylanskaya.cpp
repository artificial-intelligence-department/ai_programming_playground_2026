#include <iostream>
using namespace std;

struct Node
{
    int key;
    Node *prev;
    Node *next;
};

struct List
{
    Node *head;
    Node *tail;
    int size;
};

void pushBack(List &elements, int number)
{
    Node *node = new Node;

    node->key = number;
    node->prev = elements.tail;
    node->next = nullptr;

    if (elements.tail == nullptr)
    {
        elements.head = node;
    }
    else
    {
        elements.tail->next = node;
    }
    elements.tail = node;
    elements.size++;
}

void createList(List &elements, int n)
{
    int number;
    cout << "Введіть елементи списку: " << endl;
    for (int i = 0; i < n; i++)
    {
        if (!(cin >> number))
        {
            cout << "Помилка! Елемент має бути числом." << endl;
            return;
        }
        pushBack(elements, number);
    }
}

void printList(const List &elements)
{
    if (elements.head == nullptr)
    {
        cout << "Список порожній." << endl;
        return;
    }

    Node *current = elements.head;
    while (current != nullptr)
    {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

void deleteAfter(List &elements, int position)
{
    if (position < 1 || position >= elements.size)
    {
        cout << "Помилка! Некоректний номер елемента." << endl;
        return;
    }
    Node *current = elements.head;
    for (int i = 1; i < position; i++)
    {
        current = current->next;
    }

    Node *temp = current->next;
    current->next = temp->next;

    if (temp->next != nullptr)
    {
        temp->next->prev = current;
    }
    else
    {
        elements.tail = current;
    }
    delete temp;
    elements.size--;
}

void addDigit(List &elements, int digit)
{
    Node *add = new Node;
    add->key = digit;
    add->prev = nullptr;
    add->next = elements.head;
    if (elements.head == nullptr)
    {
        elements.tail = add;
    }
    else
    {
        elements.head->prev = add;
    }
    elements.head = add;
    elements.size++;
}

void pushFront(List &elements, int k)
{
    int digit;
    cout << "Введіть числа, які хочете додати: " << endl;
    for (int i = 0; i < k; i++)
    {
        if (!(cin >> digit))
        {
            cout << "Помилка! Треба ввести число." << endl;
            return;
        }
        addDigit(elements, digit);
    }
}

void clearList(List &elements)
{
    Node *current = elements.head;

    while (current != nullptr)
    {
        Node *temp = current->next;
        delete current;
        current = temp;
    }

    elements.head = nullptr;
    elements.tail = nullptr;
    elements.size = 0;
}

int main()
{
    int n;
    cout << "Введіть кількість елементів списку: " << endl;
    if (!(cin >> n) || n < 1)
    {
        cout << "Помилка! Кількість має бути додатнім числом." << endl;
        return 1;
    }
    List elements = {nullptr, nullptr, 0};
    createList(elements, n);

    cout << "Початковий список: " << endl;
    printList(elements);

    int position;
    cout << "Введіть номер елемента, після якого потрібно видалити елемент: " << endl;
    if (!(cin >> position))
    {
        cout << "Помилка! Номер має бути числом." << endl;
        return 1;
    }
    deleteAfter(elements, position);
    cout << "Список після видалення: " << endl;
    printList(elements);

    int k;
    cout << "Введіть кількість чисел, які хочете додати: " << endl;
    if (!(cin >> k) || k < 1)
    {
        cout << "Помилка! Кількість має бути додатнім числом." << endl;
        return 1;
    }
    pushFront(elements, k);
    cout << "Список після додавання елементів: " << endl;
    printList(elements);

    clearList(elements);
    cout << "Список після знищення: " << endl;
    printList(elements);

    return 0;
}