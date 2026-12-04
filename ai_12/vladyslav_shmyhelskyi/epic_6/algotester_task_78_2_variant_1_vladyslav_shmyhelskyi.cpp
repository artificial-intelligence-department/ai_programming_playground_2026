
#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class List
{
    class Node
    {
    public:
        T value;
        Node *prev;
        Node *next;
    };

    Node *head;
    Node *tail;
    int length;

    Node *findNode(int index)
    {
        Node *p = head;

        for (int i = 0; i < index; i++)
        {
            p = p->next;
        }

        return p;
    }

public:
    List()
    {
        head = nullptr;
        tail = nullptr;
        length = 0;
    }

    void clear()
    {
        while (head != nullptr)
        {
            eraseOne(0);
        }
    }

    void insertOne(int index, T value)
    {
        Node *p = new Node;

        p->value = value;
        p->prev = nullptr;
        p->next = nullptr;

        if (length == 0)
        {
            head = p;
            tail = p;
        }
        else if (index == 0)
        {
            p->next = head;
            head->prev = p;
            head = p;
        }
        else if (index == length)
        {
            p->prev = tail;
            tail->next = p;
            tail = p;
        }
        else
        {
            Node *right = findNode(index);
            Node *left = right->prev;

            p->prev = left;
            p->next = right;

            left->next = p;
            right->prev = p;
        }

        length++;
    }

    void eraseOne(int index)
    {
        Node *p = findNode(index);

        if (p->prev != nullptr)
        {
            p->prev->next = p->next;
        }
        else
        {
            head = p->next;
        }

        if (p->next != nullptr)
        {
            p->next->prev = p->prev;
        }
        else
        {
            tail = p->prev;
        }

        delete p;
        length--;
    }

    int size()
    {
        return length;
    }

    T get(int index)
    {
        return findNode(index)->value;
    }

    void set(int index, T value)
    {
        findNode(index)->value = value;
    }

    friend ostream &operator<<(ostream &out, List &list)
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
};

int main()
{
    int Q;
    cin >> Q;

    List<int> list;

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
                list.insertOne(index + i, value);
            }
        }
        else if (strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;

            for (int i = 0; i < n; i++)
            {
                list.eraseOne(index);
            }
        }
        else if (strcmp(command, "size") == 0)
        {
            cout << list.size() << endl;
        }
        else if (strcmp(command, "get") == 0)
        {
            int index;
            cin >> index;

            cout << list.get(index) << endl;
        }
        else if (strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;

            list.set(index, value);
        }
        else if (strcmp(command, "print") == 0)
        {
            cout << list << endl;
        }
    }

    list.clear();

    return 0;
}
