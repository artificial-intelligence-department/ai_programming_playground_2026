#include <iostream>
#include <cstring>
using namespace::std;

struct Node {
    int value;
    Node* left;
    Node* right;
    Node(int v) : value(v), left(nullptr), right(nullptr) {}
};

struct BST {
    Node* root;
    int count;

    BST() : root(nullptr), count(0) {}
    ~BST() { destroy(root); }

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    void insert(int v) {
        Node** cur = &root;
        while (*cur) {
            if (v == (*cur)->value) return;      // дублікати ігноруємо
            cur = (v < (*cur)->value) ? &(*cur)->left : &(*cur)->right;
        }
        *cur = new Node(v);
        ++count;
    }

    bool contains(int v) const {
        Node* cur = root;
        while (cur) {
            if (v == cur->value) return true;
            cur = (v < cur->value) ? cur->left : cur->right;
        }
        return false;
    }

    int size() const { return count; }

    static void print(ostream& os, Node* n, bool& first) {
        if (!n) return;
        print(os, n->left, first);
        if (!first) os << ' ';
        os << n->value;
        first = false;
        print(os, n->right, first);
    }

    friend ostream& operator<<(ostream& os, const BST& t) {
        bool first = true;
        print(os, t.root, first);
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) return 0;
    BST tree;
    char cmd[32];
    while (q--) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int v; cin >> v;
            tree.insert(v);
        } else if (strcmp(cmd, "contains") == 0) {
            int v; cin >> v;
            cout << (tree.contains(v) ? "Yes" : "No") << "\n";
        } else if (strcmp(cmd, "size") == 0) {
            cout << tree.size() << "\n";
        } else if (strcmp(cmd, "print") == 0) {
            cout << tree << "\n";
        }
    }
    return 0;
}