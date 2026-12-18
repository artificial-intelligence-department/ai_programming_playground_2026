/*
Algotester Lab 78. Варіант 1. Розв'язок 1 — структура для int, без STL.
Автор: Illia Strazhets
Група: AI-13
Завдання: власноруч реалізувати двозв'язний список і обробити Q запитів:
  insert index N a1..aN — вставити N чисел на позицію index;
  erase index n         — видалити n елементів, починаючи з index;
  size                  — вивести кількість елементів;
  get index             — вивести значення елемента;
  set index value       — змінити значення елемента;
  print                 — вивести список через пробіл (оператор <<).
Індекси починаються з 0.
*/
#include <iostream>
#include <cstring>
using namespace std;

// Вузол двозв'язного списку
struct Node
{
    int value;
    Node *prev;
    Node *next;
};

// Двозв'язний список: перший і останній вузли та кількість елементів
struct DoublyList
{
    Node *head = nullptr;
    Node *tail = nullptr;
    int size = 0;
};

// Вузол за індексом. Ідемо від ближчого кінця списку.
// Для index поза списком повертає nullptr.
Node *getNode(const DoublyList &list, int index)
{
    if (index < 0 || index >= list.size)
        return nullptr;

    Node *node;
    if (index < list.size / 2)
    {
        node = list.head;
        for (int i = 0; i < index; i++)
            node = node->next;
    }
    else
    {
        node = list.tail;
        for (int i = list.size - 1; i > index; i--)
            node = node->prev;
    }
    return node;
}

// Вставка значення перед вузлом after; after == nullptr — вставка в кінець
void insertBefore(DoublyList &list, Node *after, int value)
{
    Node *before = (after != nullptr) ? after->prev : list.tail;
    Node *node = new Node{value, before, after};

    if (before != nullptr)
        before->next = node;
    else
        list.head = node;

    if (after != nullptr)
        after->prev = node;
    else
        list.tail = node;

    list.size++;
}

// Видалення count елементів, починаючи з index
void eraseRange(DoublyList &list, int index, int count)
{
    Node *node = getNode(list, index);
    while (node != nullptr && count > 0)
    {
        Node *next = node->next;

        if (node->prev != nullptr)
            node->prev->next = node->next;
        else
            list.head = node->next;

        if (node->next != nullptr)
            node->next->prev = node->prev;
        else
            list.tail = node->prev;

        delete node;
        list.size--;
        count--;
        node = next;
    }
}

// Звільнення всіх вузлів списку
void clearList(DoublyList &list)
{
    eraseRange(list, 0, list.size);
}

// Вивід елементів списку через пробіл
ostream &operator<<(ostream &os, const DoublyList &list)
{
    for (Node *p = list.head; p != nullptr; p = p->next)
    {
        if (p != list.head)
            os << " ";
        os << p->value;
    }
    return os;
}

// Головна функція: зчитує запити й виконує їх над списком
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    DoublyList list;
    int q = 0;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        char command[16];
        cin.width(sizeof(command)); // не більше 15 символів
        cin >> command;
        if (cin.fail())
            break;

        if (strcmp(command, "insert") == 0)
        {
            int index, n;
            cin >> index >> n;
            // Вузол, перед яким вставляємо, шукаємо один раз для всіх N чисел
            Node *after = getNode(list, index);
            for (int j = 0; j < n; j++)
            {
                int value;
                cin >> value;
                insertBefore(list, after, value);
            }
        }
        else if (strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            eraseRange(list, index, n);
        }
        else if (strcmp(command, "size") == 0)
        {
            cout << list.size << "\n";
        }
        else if (strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;
            Node *node = getNode(list, index);
            if (node != nullptr)
                cout << node->value << "\n";
        }
        else if (strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;
            Node *node = getNode(list, index);
            if (node != nullptr)
                node->value = value;
        }
        else if (strcmp(command, "print") == 0)
        {
            cout << list << "\n";
        }
    }

    clearList(list);
    return 0;
}
