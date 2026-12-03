/*Алготестер lab78v1 (з використанням структур)
ШІ-14
Кравець Аліна*/
#include <iostream>

using namespace std;

const int MAX = 1000;

struct DNode
{
    int key;
    DNode *prev, *next;
};

struct DList
{
    DNode *head = nullptr, *tail = nullptr;
};

void insert (DList &l, int index, int list[], int n)
{
    if (index == 0 && l.head == nullptr)
    {
        for (int i = 0; i < n; i++)
        {
            DNode *n = new DNode {list[i], l.tail, nullptr};
            if (l.tail) l.tail->next = n;
            else l.head = n;
            l.tail = n;
        }
    }
    else
    {
        int i = 0;
        DNode *p = l.head;
        while (p != nullptr)
        {
            if (i == index) break;
            i++;
            p = p->next;
        }
        for (int j = 0; j < n; j++)
        {
            DNode *n = new DNode {list[j], p->prev, p};
            if (p->prev) 
            {
                p->prev->next = n;
                p->prev = n;
            }
            else
            {
                p->prev = n;
                l.head = n;
            }
        }
    } 
}

void erase (DList &l, int index, int n)
{
    int i = 0;
    DNode *p = l.head;
    while (p != nullptr)
    {
        if (i == index) break;
        i++;
        p = p->next;
    }
    for (int j = 0; j < n; j++)
    {
        if (p->prev) p->prev->next = p->next;
        else l.head = p->next;
        if (p->next) p->next->prev = p->prev;
        else l.tail = p->prev;
        DNode *t = p;
        p = p->next;
        delete t;
    }
}

int size (const DList &l)
{
    int s = 0;
    DNode *p = l.head;
    while (p != nullptr)
    {
        s++;
        p = p->next;
    }
    return s;
}

int get (const DList &l, int index)
{
    int i = 0;
    DNode *p = l.head;
    while (p != nullptr)
    {
        if (i == index) break;
        i++;
        p = p->next;
    }
    return p->key;
}

void set (DList &l, int index, int new_key)
{
    int i = 0;
    DNode *p = l.head;
    while (p != nullptr)
    {
        if (i == index) break;
        i++;
        p = p->next;
    }
    p->key = new_key;
}

ostream& operator<< (ostream &os, const DList &l)
{
    DNode *p = l.head;
    while (p != nullptr)
    {
        os << p->key << " ";
        p = p->next;
    }
    os << endl;
    return os;
}

int main()
{
    int q = 0;
    string query;
    DList l; 

    cin >> q;

    for (int i = 0; i < q; i++)
    {
        cin >> query;
        if (query == "insert")
        {
            int index = 0;
            int n = 0;
            int list[MAX] = {0};
            cin >> index;
            cin >> n;
            for (int i = 0; i < n; i++)
            {
                cin >> list[i];
            }
            insert(l, index, list, n);
        }
        else if (query == "erase") 
        {
            int index = 0;
            int n = 0;
            cin >> index >> n;
            erase(l, index, n);
        }
        else if (query == "size") cout << size(l) << endl;
        else if (query == "get") 
        {
            int index = 0;
            cin >> index;
            cout << get(l, index) << endl;
        }
        else if (query == "set") 
        {
            int index = 0;
            int new_key = 0;
            cin >> index >> new_key;
            set(l, index, new_key);
        }
        else if (query == "print") cout << l;
    }

    return 0;
}