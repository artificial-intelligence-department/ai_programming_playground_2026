#include <iostream>
#include <cstring>

using namespace std;

struct Node
{
    int data;
    Node* prev;
    Node* next;
};

struct DoublyList
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int sz = 0;

    Node* getNode(int index)
    {
        if (index < 0 || index >= sz)
        {
            return nullptr;
        }

        if (index < sz / 2)
        {
            Node* cur = head;
            for (int i = 0; i < index; i++)
            {
                cur = cur->next;
            }
            return cur;
        }
        else
        {
            Node* cur = tail;
            for (int i = sz - 1; i > index; i--)
            {
                cur = cur->prev;
            }
            return cur;
        }
    }

    void insert(int index, int val)
    {
        Node* right = getNode(index);
        Node* left;

        if (right != nullptr)
        {
            left = right->prev;
        }
        else
        {
            left = tail;
        }

        Node* newNode = new Node{val, left, right};

        if (left != nullptr)
        {
            left->next = newNode;
        }
        else
        {
            head = newNode;
        }

        if (right != nullptr)
        {
            right->prev = newNode;
        }
        else
        {
            tail = newNode;
        }

        sz++;
    }

    void erase(int index, int n)
    {
        Node* cur = getNode(index);

        for (int i = 0; i < n; i++)
        {
            Node* nextNode = cur->next;

            if (cur->prev != nullptr)
            {
                cur->prev->next = cur->next;
            }
            else
            {
                head = cur->next;
            }

            if (cur->next != nullptr)
            {
                cur->next->prev = cur->prev;
            }
            else
            {
                tail = cur->prev;
            }

            delete cur;
            cur = nextNode;
            sz--;
        }
    }

    int size()
    {
        return sz;
    }

    int get(int index)
    {
        return getNode(index)->data;
    }

    void set(int index, int val)
    {
        getNode(index)->data = val;
    }
};

ostream& operator<<(ostream& os, const DoublyList& list)
{
    Node* cur = list.head;
    while (cur != nullptr)
    {
        os << cur->data;
        if (cur->next != nullptr)
        {
            os << ' ';
        }
        cur = cur->next;
    }
    return os;
}

int main()
{
    DoublyList list;
    int q;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        char cmd[16];
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0)
        {
            int index, n, val;
            cin >> index >> n;
            for (int j = 0; j < n; j++)
            {
                cin >> val;
                list.insert(index + j, val);
            }
        }
        else if (strcmp(cmd, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        }
        else if (strcmp(cmd, "size") == 0)
        {
            cout << list.size() << '\n';
        }
        else if (strcmp(cmd, "get") == 0)
        {
            int index;
            cin >> index;
            cout << list.get(index) << '\n';
        }
        else if (strcmp(cmd, "set") == 0)
        {
            int index, val;
            cin >> index >> val;
            list.set(index, val);
        }
        else if (strcmp(cmd, "print") == 0)
        {
            cout << list << '\n';
        }
    }

    list.erase(0, list.sz);
    return 0;
}