/*Алготестер lab78v1 (з використанням класів)
ШІ-14
Кравець Аліна*/
#include <iostream>

using namespace std;

const int MAX = 1000;

template <typename T>
class DNode
{
    public:
    T key;
    DNode<T> *prev, *next;
};

template <typename T>
class DList
{
    private:
    DNode<T> *head = nullptr, *tail = nullptr;

    public:
    void insert(int index, T list[], int n)
    {
        if (index == 0 && head == nullptr)
        {
            for (int i = 0; i < n; i++)
            {
                DNode<T> *n = new DNode<T>;
                n->key = list[i];
                n->prev = tail;
                n->next = nullptr;
                if (tail) tail->next = n;
                else head = n;
                tail = n;
            }
        }
        else
        {
            int i = 0;
            DNode<T> *p = head;
            while (p != nullptr)
            {
                if (i == index) break;
                i++;
                p = p->next;
            }
            for (int j = 0; j < n; j++)
            {
                DNode<T> *n = new DNode<T>;
                n->key = list[j];
                n->prev = p->prev;
                n->next = p;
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
        DNode<T> *p = head;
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
            DNode<T> *t = p;
            p = p->next;
            delete t;
        }
    }
    int size()
    {
        int s = 0;
        DNode<T> *p = head;
        while (p != nullptr)
        {
            s++;
            p = p->next;
        }
        return s;
    }
    T get(int index)
    {
        int i = 0;
        DNode<T> *p = head;
        while (p != nullptr)
        {
            if (i == index) break;
            i++;
            p = p->next;
        }
        return p->key;
    }
    void set(int index, T new_key)
    {
        int i = 0;
        DNode<T> *p = head;
        while (p != nullptr)
        {
            if (i == index) break;
            i++;
            p = p->next;
        }
        p->key = new_key;
    }
    DNode<T> *getHead()
    {
        return head;
    }
};

template <typename T>
ostream& operator<<(ostream& os, DList<T> l)
    {
        DNode<T> *p = l.getHead();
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
    DList<int> l;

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
