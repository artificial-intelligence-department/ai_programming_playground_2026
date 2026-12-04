#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
struct Node
{
    T data;
    Node<T>* prev;
    Node<T>* next;
};

template <typename T>
class DoublyList
{
private:
    Node<T>* head = nullptr;
    Node<T>* tail = nullptr;
    int sz = 0;

    Node<T>* getNode(int index) const
    {
        if (index < 0 || index >= sz)
        {
            return nullptr;
        }

        if (index < sz / 2)
        {
            Node<T>* cur = head;
            for (int i = 0; i < index; i++)
            {
                cur = cur->next;
            }
            return cur;
        }
        else
        {
            Node<T>* cur = tail;
            for (int i = sz - 1; i > index; i--)
            {
                cur = cur->prev;
            }
            return cur;
        }
    }

public:
    ~DoublyList()
    {
        erase(0, sz);
    }

    void insert(int index, T val)
    {
        Node<T>* right = getNode(index);
        Node<T>* left;

        if (right != nullptr)
        {
            left = right->prev;
        }
        else
        {
            left = tail;
        }

        Node<T>* newNode = new Node<T>{val, left, right};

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
        Node<T>* cur = getNode(index);

        for (int i = 0; i < n; i++)
        {
            Node<T>* nextNode = cur->next;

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

    int size() const
    {
        return sz;
    }

    T get(int index) const
    {
        return getNode(index)->data;
    }

    void set(int index, T val)
    {
        getNode(index)->data = val;
    }

    template <typename U>
    friend ostream& operator<<(ostream& os, const DoublyList<U>& list);
};

template <typename T>
ostream& operator<<(ostream& os, const DoublyList<T>& list)
{
    Node<T>* cur = list.head;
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
    DoublyList<int> list;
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

    return 0;
}