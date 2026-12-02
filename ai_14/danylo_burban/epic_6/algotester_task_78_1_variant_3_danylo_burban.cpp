#include <iostream>
using namespace std;
struct Tree
{

    int data;
    Tree *low = nullptr;
    Tree *high = nullptr;
};
void insert(Tree *&root, int value)
{
    if (root==nullptr)
    {
        root=new Tree{value,nullptr,nullptr};
    }
    else
    {
        if (value < root->data && root->low == nullptr)
        {
            root->low = new Tree{value};
        }
        else if (value < root->data && root->low != nullptr)
        {
            insert(root->low,value);
        }
        if (value > root->data && root->high == nullptr)
        {
            root->high = new Tree{value};
        }
        else if (value > root->data && root->high != nullptr)
        {
            insert(root->high,value);
        }
    }
}

bool contains(Tree *root,int value)
{
    if (root==nullptr)
    {
        return 0;
    }

    if (value < root->data)
    {
        if (root->low == nullptr)
            return 0;
        return contains(root->low,value);
    }
    else if (value > root->data)
    {
        if (root->high == nullptr)
            return 0;
        return contains(root->high,value);
    }
    else
    {
        return 1;
    }
}

int size(Tree *root)
{
    int num = 0;
    if (root==nullptr)
    {
        return 0;
    }
    else
    {
        if (root->low != nullptr)
        {
            num += size(root->low);
        }
        if (root->high != nullptr)
        {
            num += size(root->high);
        }
    }
    return ++num;
}
ostream &operator<<(ostream &out, Tree *&root)
{
    if (root == nullptr)
    {
        return out;
    }

    if (root->low != nullptr)
    {
        out << root->low;
    }

    out << root->data << " ";

    if (root->high != nullptr)
    {
        out << root->high;
    }

    return out;
}
int main()
{
    Tree *root = nullptr;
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
            insert(root, data);
        }
        if (command == "print")
        {
            cout << root;
            cout << endl;
        }
        if (command == "contains")
        {
            bool c = contains(root, data);
            if (c)
            {
                cout << "Yes";
            }
            else
            {
                cout << "No";
            }
            cout << endl;
        }
        if (command == "size")
        {
            cout << size(root);
            cout << endl;
        }
    }

    return 0;
}