/*
Задача: Lab 78 Task 2 (Variant - 1)
Виконав: Афанасьєв Олексій (ШІ-14)
*/

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
struct DNode
{
    T key;
    DNode<T>* next;
    DNode<T>* prev;
};

template <typename T>
class DList
{

private:
    DNode<T>* head;
    DNode<T>* tail;
    int count;

    DNode<T>* getNode(int index) const
    {
        DNode<T>* p = head;

        for(int i = 0; i < index; i++)
        {
            p = p->next;
        }
        return p;
    }

public:
    DList(): head(nullptr), tail(nullptr), count(0){}
    DList(const DList&) = delete;
    DList& operator=(const DList&) = delete;

    ~DList()
    {
        clear();
    }

    void insert(int index, T value)
    {
        DNode<T>* p = new DNode<T>;
        p->key = value;
        p->next = nullptr;
        p->prev = nullptr;

        if(index == 0)
        {
            if(head != nullptr)
            {
                head->prev = p;
            }
            else
            {
                tail = p;
            }

            p->next = head;
            head = p; 
        }
        else if(index == count)
        {
            p->prev = tail;
            tail->next = p;
            tail = p;
        }

        else
        {
            DNode<T>* t = head;

            for(int i = 0; i < index; i++)
            {
                t = t->next;
            }

            p->next = t;
            p->prev = t->prev;
            t->prev->next = p;
            t->prev = p;
        }

        count++;
    }

    void erase(int index, int n)
    {
        if(n == 0) return;

        DNode<T>* p = getNode(index);

        for(int i = 0; i < n; i++)
        {
            DNode<T>* next = p->next;

            if(p->prev != nullptr)
            {
                p->prev->next = p->next;
            }
            else head = p->next;

            if(p->next != nullptr)
            {
                p->next->prev = p->prev;
            }
            else tail = p->prev;

            delete p;
            p = next;
            count--;
        }
    }

    int size() const
    {
        return count;
    }

    T get(int index) const
    {
        return getNode(index)->key;
    }

    void set(int index, T value)
    {
        getNode(index)->key = value;
    }

    void clear()
    {
        DNode<T>*  p = head;

        while(p!=nullptr)
        {
            DNode<T>* next = p->next;
            delete p;
            p = next;
        }

        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    friend ostream& operator<<(ostream& out, const DList &dlist)
    {
        DNode<T>* p = dlist.head;

        while(p != nullptr)
        {
            out << p->key << " ";

            p = p->next;
        }

        return out;
    }
};

int main()
{
    int Q;
    cin >> Q;

    DList<int> dlist;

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
                dlist.insert(index + i, value);
            }
        }
        else if(strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;

            dlist.erase(index, n);
        }
        else if(strcmp(command, "size") == 0)
        {
            cout << dlist.size() << endl;
        }
        else if(strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;

            cout  << dlist.get(index) << endl;
        }
        else if(strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;

            dlist.set(index, value);
        }
        else if(strcmp(command, "print") == 0)
        {
            cout << dlist << endl;
        }
    }

    return 0;
}
