#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class Tree
{
private:
    struct Node
    {
        T value;
        Node *left;
        Node *right;
    };

    Node *root;
    int count;

    void printTree(const Node *current, ostream &out) const
    {
        if (current == nullptr)
        {
            return;
        }

        printTree(current->left, out);

        out << current->value << " ";

        printTree(current->right, out);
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

public:
    Tree()
    {
        root = nullptr;
        count = 0;
    }

    ~Tree()
    {
        clearTree(root);
    }

    Tree(const Tree &) = delete;
    Tree &operator=(const Tree &) = delete;

    void insert(T value)
    {
        if (root == nullptr)
        {
            Node *node = new Node;

            node->value = value;
            node->left = nullptr;
            node->right = nullptr;

            root = node;
            count++;
            return;
        }

        Node *current = root;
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

        count++;
    }

    bool contains(T value) const
    {
        const Node *current = root;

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

    int size() const
    {
        return count;
    }

    friend ostream &operator<<(ostream &out, const Tree &tree)
    {
        tree.printTree(tree.root, out);

        return out;
    }
};

int main()
{
    int q;
    cin >> q;

    Tree<int> tree;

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
            tree.insert(value);
            break;

        case 2:
            cin >> value;

            if (tree.contains(value))
            {
                cout << "Yes" << endl;
            }
            else
            {
                cout << "No" << endl;
            }

            break;

        case 3:
            cout << tree.size() << endl;
            break;

        case 4:
            cout << tree << endl;
            break;
        }
    }

    return 0;
}
