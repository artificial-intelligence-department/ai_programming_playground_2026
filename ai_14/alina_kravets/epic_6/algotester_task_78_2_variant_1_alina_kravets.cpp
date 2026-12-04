/*Алготестер lab78v1 (з використанням класів)
ШІ-14
Кравець Аліна*/
#include <iostream>

using namespace std;

const int MAX = 1000;

class DNode
{
    public:
    int key;
    DNode *prev, *next;
};

class DList
{
    private:
    DNode *head = nullptr, *tail = nullptr;

    public:
    void insert(int index, int list[], int n)
    {
        if (index == 0 && head == nullptr)
        {
            for (int i = 0; i < n; i++)
            {
                DNode *n = new DNode{list[i], tail, nullptr};
                if (tail) tail->next = n;
                else head = n;
                tail = n;
            }
        }
        else
        {
            int i = 0;
            DNode *p = head;
            while (p != nullptr)
            {
                if (i == index) break;
                i++;
                p = p->next;
            }
            for (int j = 0; j < n; j++)
            {
                DNode *n = new DNode{list[j], p->prev, p};
                if (p->prev)
                {
                    p->prev->next = n;
                    p->prev = n;
                }
                else
                {
                    p->prev = n;
                    head = n;
                }
            }
        }
    }
    void erase(int index, int n)
    {
        int i = 0;
        DNode *p = head;
        while (p != nullptr)
        {
            if (i == index) break;
            i++;
            p = p->next;
        }
        for (int j = 0; j < n; j++)
        {
            if (p->prev) p->prev->next = p->next;
            else head = p->next;
            if (p->next) p->next->prev = p->prev;
            else tail = p->prev;
            DNode *t = p;
            p = p->next;
            delete t;
        }
    }
    int size()
    {
        int s = 0;
        DNode *p = head;
        while (p != nullptr)
        {
            s++;
            p = p->next;
        }
        return s;
    }
    int get(int index)
    {
        int i = 0;
        DNode *p = head;
        while (p != nullptr)
        {
            if (i == index) break;
            i++;
            p = p->next;
        }
        return p->key;
    }
    void set(int index, int new_key)
    {
        int i = 0;
        DNode *p = head;
        while (p != nullptr)
        {
            if (i == index) break;
            i++;
            p = p->next;
        }
        p->key = new_key;
    }
    DNode *getHead()
    {
        return head;
    }
};

ostream& operator<<(ostream& os, DList l)
    {
        DNode *p = l.getHead();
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
            l.insert(index, list, n);
        }
        else if (query == "erase")
        {
            int index = 0;
            int n = 0;
            cin >> index >> n;
            l.erase(index, n);
        }
        else if (query == "size") cout << l.size() << endl;
        else if (query == "get")
        {
            int index = 0;
            cin >> index;
            cout << l.get(index) << endl;
        }
        else if (query == "set")
        {
            int index = 0;
            int new_key = 0;
            cin >> index >> new_key;
            l.set(index, new_key);
        }
        else if (query == "print") cout << l;
    }

    return 0;
}