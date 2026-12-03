
#include <iostream>
#include <cstring>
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

Node *findNode(List &list, int index)
{
    Node *p = list.head;

    for (int i = 0; i < index; i++)
    {
        p = p->next;
    }

    return p;
}

void insertOne(List &list, int index, int value)
{
    Node *p = new Node;

    p->value = value;
    p->prev = nullptr;
    p->next = nullptr;

    if (list.size == 0)
    {
        list.head = p;
        list.tail = p;
    }
    else if (index == 0)
    {
        p->next = list.head;
        list.head->prev = p;
        list.head = p;
    }
    else if (index == list.size)
    {
        p->prev = list.tail;
        list.tail->next = p;
        list.tail = p;
    }
    else
    {
        Node *right = findNode(list, index);
        Node *left = right->prev;

        p->prev = left;
        p->next = right;

        left->next = p;
        right->prev = p;
    }

    list.size++;
}


void eraseOne(List &list, int index)
{
    Node *p = findNode(list, index);

    if (p->prev != nullptr)
    {
        p->prev->next = p->next;
    }
    else
    {
        list.head = p->next;
    }

    if (p->next != nullptr)
    {
        p->next->prev = p->prev;
    }
    else
    {
        list.tail = p->prev;
    }

    delete p;
    list.size--;
}

ostream &operator<<(ostream &out, List &list)
{
    Node *p = list.head;

    while (p != nullptr)
    {
        out << p->value;

        if (p->next != nullptr)
        {
            out << " ";
        }

        p = p->next;
    }

    return out;
}


void clearList(List &list)
{
    while (list.head != nullptr)
    {
        eraseOne(list, 0);
    }
}

int main()
{
    int Q;
    cin >> Q;

    List list{nullptr, nullptr, 0};

    char command[12];

    for (int q = 0; q < Q; q++)
    {
        cin >> command;

        if (strcmp(command, "insert") == 0)
        {
            int index, n, value;
            cin >> index >> n;

            for (int i = 0; i < n; i++)
            {
                cin >> value;
                insertOne(list, index + i, value);
            }
        }
        else if (strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;

            for (int i = 0; i < n; i++)
            {
                eraseOne(list, index);
            }
        }
        else if (strcmp(command, "size") == 0)
        {
            cout << list.size << endl;
        }
        else if (strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;

            cout << findNode(list, index)->value << endl;
        }
        else if (strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;

            findNode(list, index)->value = value;
        }
        else if (strcmp(command, "print") == 0)
        {
            cout << list << endl;
        }
    }

    clearList(list);

    return 0;
}
