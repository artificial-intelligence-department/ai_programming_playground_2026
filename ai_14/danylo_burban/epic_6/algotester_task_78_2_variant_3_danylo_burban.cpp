#include <iostream>
#include <string>
using namespace std;

template <typename T>
class Tree
{
private:
    T data;
    Tree *low = nullptr;
    Tree *high = nullptr;
    bool empty = true;

public:
    Tree() = default;

    Tree(T value)
    {
        data = value;
        empty = false;
    }

    void insert(T value)
    {
        if (empty)
        {
            data = value;
            empty = false;
        }
        else
        {
            if (value < data && low == nullptr)
            {
                low = new Tree(value);
            }
            else if (value < data && low != nullptr)
            {
                low->insert(value);
            }
            else if (value > data && high == nullptr)
            {
                high = new Tree(value);
            }
            else if (value > data && high != nullptr)
            {
                high->insert(value);
            }
        }
    }

    bool contains(T value)
    {
        if (empty)
        {
            return false;
        }

        if (value < data)
        {
            if (low == nullptr)
                return false;
            return low->contains(value);
        }
        else if (value > data)
        {
            if (high == nullptr)
                return false;
            return high->contains(value);
        }
        else
        {
            return true;
        }
    }

    int size()
    {
        if (empty)
        {
            return 0;
        }

        int num = 0;
        if (low != nullptr)
        {
            num += low->size();
        }
        if (high != nullptr)
        {
            num += high->size();
        }
        return ++num;
    }

    friend ostream &operator<<(ostream &out, Tree &tree)
    {
        if (tree.empty)
        {
            return out;
        }

        if (tree.low != nullptr)
        {
            out << *tree.low;
        }

        out << tree.data << " ";

        if (tree.high != nullptr)
        {
            out << *tree.high;
        }

        return out;
    }
};

int main()
{
    Tree<int> tree;
    int N;
    string command;
    int data;
    cin >> N;

    for (int i = 0; i < N; i++)
    {
        cin >> command;
        if (command != "print" && command != "size")
        {
            cin >> data;
        }

        if (command == "insert")
        {
            tree.insert(data);
        }
        if (command == "print")
        {
            cout << tree << endl;
        }
        if (command == "contains")
        {
            if (tree.contains(data))
            {
                cout << "Yes" << endl;
            }
            else
            {
                cout << "No" << endl;
            }
        }
        if (command == "size")
        {
            cout << tree.size() << endl;
        }
    }

    return 0;
}