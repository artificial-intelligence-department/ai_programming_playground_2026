#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    int value;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(int v)
    {
        value = v;
    }
};

struct BST {
    Node* root;
    int count;

    BST()
    {
        root = nullptr;
        count = 0;
    };

    static void clear(Node* n) {
        if (!n) return;
        clear(n->left);
        clear(n->right);
        delete n;
    }

    void insert(int v) {
        if (!root) {
            root = new Node(v);
            ++count;
            return;
        }
        Node* cur = root;
        while (true) {
            if (v == cur->value) return;
            if (v < cur->value) 
            {
                if (!cur->left)
                { cur->left = new Node(v);
                    ++count;
                    return;
                }
                cur = cur->left;
            }
            else
            {
                if (!cur->right)
                {
                    cur->right = new Node(v);
                    ++count; return;
                }
                cur = cur->right;
            }
        }
    }

    bool contains(int v) const {
        Node* cur = root;
        while (cur)
        {
            if (v == cur->value)
            return true;
            cur = (v < cur->value) ? cur->left : cur->right;
        }
        return false;
    }

    int size() const { 
        return count; 
    }

    static void printNode(ostream& os, const Node* n) {
        if (!n) return;
        printNode(os, n->left);
        os << n->value << ' ';
        printNode(os, n->right);
    }

    ~BST() { 
        clear(root); 
    }
};

ostream& operator<<(ostream& os, const BST& t) {
    BST::printNode(os, t.root);
    return os;
}

int main() {
    int q;
    if (!(cin >> q)) return 0;
    BST tree;
    while (q--) {
        char cmd[32];
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0)
        {
            int v; 
            cin >> v;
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
            cout << tree.size() << "\n";
        } 
        else if (strcmp(cmd, "print") == 0)
        {
            cout << tree << "\n";
        }
    }
    return 0;
}