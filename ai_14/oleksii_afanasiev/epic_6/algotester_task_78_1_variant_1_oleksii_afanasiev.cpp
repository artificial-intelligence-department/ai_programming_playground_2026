/*
Задача: Lab 78 Task 1 (Variant - 1)
Виконав: Афанасьєв Олексій (ШІ-14)
*/

#include <iostream>
#include <cstring>

using namespace std;

struct DNode
{
    int key;
    DNode* next;
    DNode* prev;
};

struct DList
{
    DNode* head;
    DNode* tail;
    int size;
};

DNode* getNode(const DList& list, int index)
{
    DNode* p = list.head;

    for(int i = 0; i < index; i++)
    {
        p = p->next;
    }
    return p;
}

void insert(DList &dlist, int index, int value)
{
    DNode* p = new DNode;
    p->key = value;
    p->next = nullptr;
    p->prev = nullptr;

    if(index == 0)
    {
        if(dlist.head != nullptr)
        {
            dlist.head->prev = p;
        }
        else
        {
            dlist.tail = p;
        }

        p->next = dlist.head;
        dlist.head = p; 
    }
    else if(index == dlist.size)
    {
        p->prev = dlist.tail;
        dlist.tail->next = p;
        dlist.tail = p;
    }

    else
    {
        DNode* t = dlist.head;

        for(int i = 0; i < index; i++)
        {
            t = t->next;
        }

        p->next = t;
        p->prev = t->prev;
        t->prev->next = p;
        t->prev = p;
    }

    dlist.size++;
}

void erase(DList &dlist, int index, int n)
{
    if(n == 0) return;

    DNode* p = getNode(dlist, index);

    for(int i = 0; i < n; i++)
    {
        DNode* next = p->next;

        if(p->prev != nullptr)
        {
            p->prev->next = p->next;
        }
        else dlist.head = p->next;

        if(p->next != nullptr)
        {
            p->next->prev = p->prev;
        }
        else dlist.tail = p->prev;

        delete p;
        p = next;
        dlist.size--;
    }
}

int size(const DList &dlist)
{
    return dlist.size;
}

int get(const DList& dlist, int index)
{
    return getNode(dlist, index)->key;
}

void set(DList &dlist, int index, int value)
{
    getNode(dlist, index)->key = value;
}

ostream& operator<<(ostream& out, const DList &dlist)
{
    DNode* p = dlist.head;

    while(p != nullptr)
    {
        out << p->key << " ";

        p = p->next;
    }

    return out;
}

void clearList(DList &dlist)
{
    erase(dlist, 0, dlist.size);
}

int main()
{
    int Q;
    cin >> Q;

    DList dlist = {nullptr, nullptr, 0};

    for(int i = 0; i < Q; i++)
    {
        char command[20];
        cin >> command;

        if(strcmp(command, "insert") == 0)
        {
            int index, n, value;
            cin >> index >> n;

            for(int i = 0; i < n; i++)
            {
                cin >> value;
                insert(dlist, index + i, value);
            }
        }
        else if(strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;

            erase(dlist, index, n);
        }
        else if(strcmp(command, "size") == 0)
        {
            cout << size(dlist) << endl;
        }
        else if(strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;

            cout  << get(dlist, index) << endl;
        }
        else if(strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;

            set(dlist, index, value);
        }
        else if(strcmp(command, "print") == 0)
        {
            cout << dlist << endl;
        }
    }

    clearList(dlist);

    return 0;
}
