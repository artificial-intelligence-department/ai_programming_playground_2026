#include <iostream>
#include <string>


template <typename T>
class Node
{
public:
    T key;
    Node<T> *left;
    Node<T> *right;
    Node<T> *parent;
};

template <typename T>
std::ostream &operator<<(std::ostream &os, const Node<T> *node)
{
    return os << node->key;
}

template <typename T>
class BST
{
    Node<T> *root;
    size_t count;

    void clear(Node<T> *node)
    {
        if (node == nullptr)
            return;
        clear(node->right);
        clear(node->left);
        delete node;
    }

public:

    BST()
    {
        root = nullptr;
        count = 0;
    }

    void insert(T value)
    {
        if (root == nullptr)
        {
            Node<T> *new_node = new Node<T>{value, nullptr, nullptr, nullptr};
            root = new_node;
            count++;
            return;
        }
        else
        {
            Node<T> *ptr = root;
            Node<T> *parent = nullptr;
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
            Node<T> *new_node = new Node<T>{value, nullptr, nullptr, nullptr};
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

    void contains(T value)
    {
        if (root == nullptr)
            std::cout << "No" << std::endl;
        else
        {
            Node<T> *ptr = root;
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

    void inorder(Node<T> *node)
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

    ~BST()
    {
        clear(root);
    }
};

int main()
{
    BST<int> tree;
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