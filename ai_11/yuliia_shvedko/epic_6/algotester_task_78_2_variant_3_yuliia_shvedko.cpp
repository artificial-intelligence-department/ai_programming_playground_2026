#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class BST {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;
        Node(const T& v)
        {
            value = v;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int count;

    static void clear(Node* n) {
        if (!n) return;
        clear(n->left);
        clear(n->right);
        delete n;
    }

    static void printNode(ostream& os, const Node* n) {
        if (!n) return;
        printNode(os, n->left);
        os << n->value << ' ';
        printNode(os, n->right);
    }

public:
    BST()
    {
        root = nullptr;
        count = 0;
    };

    void insert(const T& v) {
        if (!root) {
            root = new Node(v);
            ++count;
            return;
        }
        Node* cur = root;
        while (true) {
            if (v < cur->value)
            {
                if (!cur->left) 
                {
                    cur->left = new Node(v);
                    ++count;
                    return;
                }
                cur = cur->left;
            } 
            else if (cur->value < v)
            {
                if (!cur->right)
                {
                    cur->right = new Node(v);
                    ++count; return;
                }
                cur = cur->right;
            } 
            else
            {
                return;
            }
        }
    }

    bool contains(const T& v) const {
        Node* cur = root;
        while (cur) {
            if (v < cur->value)
            cur = cur->left;
            else if (cur->value < v)
            cur = cur->right;
            else return true;
        }
        return false;
    }

    int size() const { 
        return count; 
    }

    friend ostream& operator<<(ostream& os, const BST& t) {
        printNode(os, t.root);
        return os;
    }

    ~BST() {
        clear(root);
    }
};

int main() {
    int q;
    if (!(cin >> q)) return 0;
    BST<int> tree;
    while (q--) {
        char cmd[32];
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0)
        {
            int v; cin >> v;
            tree.insert(v);
        } 
        else if (strcmp(cmd, "contains") == 0)
        {
            int v;
            cin >> v;
            cout << (tree.contains(v) ? "Yes" : "No") << endl;
        }
        else if (strcmp(cmd, "size") == 0)
        {
            cout << tree.size() << endl;
        }
        else if (strcmp(cmd, "print") == 0)
        {
            cout << tree << endl;
        }
    }
    return 0;
}