#include <iostream>
#include <string>

using namespace std;

template <typename T>
class BST {
    struct Node {
        T val;
        Node *l = nullptr, *r = nullptr;
        Node(T v) : val(v) {}
    };
    Node* root = nullptr;
    int sz = 0;

    Node* add(Node* n, T v) {
        if (!n) { sz++; return new Node(v); }
        if (v < n->val) n->l = add(n->l, v);
        else if (v > n->val) n->r = add(n->r, v);
        return n;
    }

    bool find(Node* n, T v) const {
        if (!n) return false;
        if (v == n->val) return true;
        return v < n->val ? find(n->l, v) : find(n->r, v);
    }

    void out(ostream& os, Node* n, bool& first) const {
        if (!n) return;
        out(os, n->l, first);
        if (!first) os << " ";
        os << n->val;
        first = false;
        out(os, n->r, first);
    }

public:
    void insert(T v) { root = add(root, v); }
    bool contains(T v) const { return find(root, v); }
    int size() const { return sz; }

    friend ostream& operator<<(ostream& os, const BST<T>& t) {
        bool first = true;
        t.out(os, t.root, first);
        return os;
    }
};

int main() {
    int q, v;
    string cmd;
    cin >> q;
    BST<int> t;

    while (q--) {
        cin >> cmd;
        if (cmd == "insert") { cin >> v; t.insert(v); }
        else if (cmd == "contains") { cin >> v; cout << (t.contains(v) ? "Yes\n" : "No\n"); }
        else if (cmd == "size") cout << t.size() << "\n";
        else if (cmd == "print") cout << t << "\n";
    }
}