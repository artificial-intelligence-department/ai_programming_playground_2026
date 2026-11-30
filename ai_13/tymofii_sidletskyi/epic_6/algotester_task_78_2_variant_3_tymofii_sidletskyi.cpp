#include <iostream>
#include <cstring>
using namespace::std;

template <typename T>
class BST {
    struct Node {
        T value;
        Node* left;
        Node* right;
        Node(const T& v) : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int count;

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    static void print(ostream& os, Node* n, bool& first) {
        if (!n) return;
        print(os, n->left, first);
        if (!first) os << ' ';
        os << n->value;
        first = false;
        print(os, n->right, first);
    }

public:
    BST() : root(nullptr), count(0) {}
    ~BST() { destroy(root); }

    void insert(const T& v) {
        Node** cur = &root;
        while (*cur) {
            if (v == (*cur)->value) return;      // дублікати ігноруємо
            cur = (v < (*cur)->value) ? &(*cur)->left : &(*cur)->right;
        }
        *cur = new Node(v);
        ++count;
    }

    bool contains(const T& v) const {
        Node* cur = root;
        while (cur) {
            if (v == cur->value) return true;
            cur = (v < cur->value) ? cur->left : cur->right;
        }
        return false;
    }

    int size() const { return count; }

    friend ostream& operator<<(ostream& os, const BST<T>& t) {
        bool first = true;
        print(os, t.root, first);
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) return 0;
    BST<int> tree;
    char cmd[32];
    while (q--) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int v; 
            cin >> v;
            tree.insert(v);
        } else if (strcmp(cmd, "contains") == 0) {
            int v; 
            cin >> v;
            cout << (tree.contains(v) ? "Yes" : "No") << "\n";
        } else if (strcmp(cmd, "size") == 0) {
            cout << tree.size() << "\n";
        } else if (strcmp(cmd, "print") == 0) {
            cout << tree << "\n";
        }
    }
    return 0;
}