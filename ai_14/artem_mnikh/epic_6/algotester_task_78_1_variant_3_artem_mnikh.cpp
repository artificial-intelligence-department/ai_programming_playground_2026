#include <iostream>
#include <string>
using namespace std;

struct Node
{
    Node* left;
    int value;
    Node* right;
};

struct BinaryTree
{
    Node* root;
    int size;

    void sizeofbst() { cout << size << endl; }

    void insert(int value) { add(root, value); }

    void contains(int value) { cout << (check(root, value) ? "Yes" : "No") << endl; }

   private:
    void add(Node*& currentNode, int value)
    {
        if (currentNode == nullptr)
        {
            currentNode = new Node{nullptr, value, nullptr};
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

    bool check(Node* currentNode, int value)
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
        else if (value < currentNode->value)
        {
            return check(currentNode->left, value);
        }
    }

   public:
    void destroy(Node* currentNode)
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
    void allElements(Node* currentNode, ostream& os) const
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

ostream& operator<<(ostream& os, const BinaryTree& bst)
{
    bst.print(os);
    return os;
}

int main()
{
    int n, v;
    cin >> n;
    BinaryTree bst{nullptr, 0};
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
