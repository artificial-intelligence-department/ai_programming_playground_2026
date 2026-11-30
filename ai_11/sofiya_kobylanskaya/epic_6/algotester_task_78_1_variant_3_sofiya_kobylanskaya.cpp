#include <iostream>
#include <cstring>
using namespace std;

struct Node
{
    int value;
    Node *left;
    Node *right;
};

struct Tree
{
    Node *root;
    int size;
};

void insert(Tree &tree, int value)
{
    if (tree.root == nullptr)
    {
        Node *node = new Node;

        node->value = value;
        node->left = nullptr;
        node->right = nullptr;

        tree.root = node;
        tree.size++;
    }

    Node *current = tree.root;
    Node *parent = nullptr;

    while (current != nullptr)
    {
        parent = current;

        if (value < current->value)
        {
            current = current->left;
        }
        else if (value > current->value)
        {
            current = current->right;
        }
        else
        {
            return;
        }
    }

    Node *node = new Node;

    node->value = value;
    node->left = nullptr;
    node->right = nullptr;

    if (value < parent->value)
    {
        parent->left = node;
    }
    else
    {
        parent->right = node;
    }

    tree.size++;
    return;
}

bool contains(const Tree &tree, int value)
{
    const Node *current = tree.root;

    while (current != nullptr)
    {
        if (value < current->value)
        {
            current = current->left;
        }
        else if (value > current->value)
        {
            current = current->right;
        }
        else
        {
            return true;
        }
    }

    return false;
}

int size(const Tree &tree)
{
    return tree.size;
}

void printTree(const Node *current, ostream &out)
{
    if (current == nullptr)
    {
        return;
    }

    printTree(current->left, out);
    out << current->value << " ";
    printTree(current->right, out);
}
ostream &operator<<(ostream &out, const Tree &tree)
{
    printTree(tree.root, out);

    return out;
}

void clearTree(Node *current)
{
    if (current == nullptr)
    {
        return;
    }

    clearTree(current->left);
    clearTree(current->right);

    delete current;
}

int main()
{
    int q;
    cin >> q;

    Tree tree = {nullptr, 0};

    char command[20];

    for (int i = 0; i < q; i++)
    {
        cin >> command;

        int choice = 0;

        if (strcmp(command, "insert") == 0)
            choice = 1;
        else if (strcmp(command, "contains") == 0)
            choice = 2;
        else if (strcmp(command, "size") == 0)
            choice = 3;
        else if (strcmp(command, "print") == 0)
            choice = 4;

        int value;
        switch (choice)
        {
        case 1:
            cin >> value;
            insert(tree, value);
            break;

        case 2:
            cin >> value;
            if (contains(tree, value))
            {
                cout << "Yes" << endl;
            }
            else
            {
                cout << "No" << endl;
            }
            break;

        case 3:
            cout << size(tree) << endl;
            break;

        case 4:
            cout << tree << endl;
            break;
        }
    }

    clearTree(tree.root);

    tree.root = nullptr;
    tree.size = 0;

    return 0;
}