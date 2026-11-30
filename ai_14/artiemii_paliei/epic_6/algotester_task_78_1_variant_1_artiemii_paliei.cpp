#include <iostream>
#include <string>

struct Node
{
    Node *parent;
    Node *left;
    Node *right;
    int key;
};

std::ostream &operator<<(std::ostream &os, const Node *node)
{
    return os << node->key;
}

struct BST
{
    Node *root;
    size_t count;

    BST()
    {
        root = nullptr;
        count = 0;
    }

    void insert(int value)
    {
        if (root == nullptr)
        {
            Node *new_node = new Node{nullptr, nullptr, nullptr, value};
            root = new_node;
            count++;
            return;
        }
        else
        {
            Node *ptr = root;
            Node *parent = nullptr;
            while (ptr != nullptr)
            {
                parent = ptr;
                if (value < ptr->key)
                    ptr = ptr->left;
                else if ((value > ptr->key))
                    ptr = ptr->right;
                else
                    return;
            }
            Node *new_node = new Node{nullptr, nullptr, nullptr, value};
            if (new_node->key < parent->key)
            {
                parent->left = new_node;
                new_node->parent = parent;
            }
            else
            {
                parent->right = new_node;
                new_node->parent = parent;
            }
            count++;
        }
    }

    void contains(int value)
    {
        if (root == nullptr)
            std::cout << "No" << std::endl;
        else
        {
            Node *ptr = root;
            while (ptr != nullptr)
            {
                if (ptr->key > value)
                    ptr = ptr->left;
                else if (ptr->key < value)
                    ptr = ptr->right;
                else
                {
                    std::cout << "Yes" << std::endl;
                    return;
                }
            }
            std::cout << "No" << std::endl;
        }
    }

    void size()
    {
        std::cout << count << std::endl;
    }

    void inorder(Node *node)
    {
        if (node == nullptr)
            return;
        inorder(node->left);
        std::cout << node << " ";
        inorder(node->right);
    }

    void print()
    {
        inorder(root);
        std::cout << std::endl;
    }

    void clear(Node *node)
    {
        if (node == nullptr)
            return;
        clear(node->right);
        clear(node->left);
        delete node;
    }

    ~BST()
    {
        clear(root);
    }
};

int main()
{
    BST tree;
    int q, v;
    std::string query;

    std::cin >> q;

    for (int i = 0; i < q; i++)
    {
        std::cin >> query;
        switch (query[0])
        {
        case 'i':
            std::cin >> v;
            tree.insert(v);
            break;
        case 'c':
            std::cin >> v;
            tree.contains(v);
            break;
        case 's':
            tree.size();
            break;
        case 'p':
            tree.print();
            break;
        default:
            return 1;
        }
    }

    return 0;
}