#include <iostream>
#include <string>
using namespace std;

template <typename T>
struct Node
{
    Node<T>* left;
    T value;
    Node<T>* right;
};

template <typename T>
struct BinaryTree
{
    Node<T>* root;
    int size;

    void sizeofbst() { cout << size << endl; }

    void insert(T value) { add(root, value); }

    void contains(T value) { cout << (check(root, value) ? "Yes" : "No") << endl; }

   private:
    void add(Node<T>*& currentNode, T value)
    {
        if (currentNode == nullptr)
        {
            currentNode = new Node<T>{nullptr, value, nullptr};
            size++;
            return;
        }
        if (value > currentNode->value)
        {
            add(currentNode->right, value);
        }
        else if (value < currentNode->value)
        {
            add(currentNode->left, value);
        }
    }

    bool check(Node<T>* currentNode, T value)
    {
        if (currentNode == nullptr)
        {
            return false;
        }
        if (value == currentNode->value)
        {
            return true;
        }
        if (value > currentNode->value)
        {
            return check(currentNode->right, value);
        }
        else
        {
            return check(currentNode->left, value);
        }
    }

   public:
    void destroy(Node<T>* currentNode)
    {
        if (currentNode == nullptr)
        {
            return;
        }
        destroy(currentNode->left);
        destroy(currentNode->right);
        delete currentNode;
    }

    ~BinaryTree() { destroy(root); }

    void print(ostream& os) const { allElements(root, os); }

    void allElements(Node<T>* currentNode, ostream& os) const
    {
        if (currentNode == nullptr)
        {
            return;
        }
        allElements(currentNode->left, os);
        os << currentNode->value << ' ';
        allElements(currentNode->right, os);
    }
};

template <typename T>
ostream& operator<<(ostream& os, const BinaryTree<T>& bst)
{
    bst.print(os);
    return os;
}

int main()
{
    int n;
    int v;
    cin >> n;

    BinaryTree<int> bst{nullptr, 0};

    for (int _ = 0; _ < n; _++)
    {
        string cmd;
        cin >> cmd;

        if (cmd == "insert")
        {
            cin >> v;
            bst.insert(v);
        }
        else if (cmd == "contains")
        {
            cin >> v;
            bst.contains(v);
        }
        else if (cmd == "size")
        {
            bst.sizeofbst();
        }
        else if (cmd == "print")
        {
            cout << bst << endl;
        }
    }
}
