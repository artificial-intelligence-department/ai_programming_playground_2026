#include <iostream>
#include <string>

using namespace std;

struct Node {
    int val;
    Node *l = nullptr, *r = nullptr;
    Node(int v) : val(v) {}
};

struct BST {
    Node* root = nullptr;
    int sz = 0;

    Node* add(Node* n, int v) {
        if (!n) { sz++; return new Node(v); }
        if (v < n->val) n->l = add(n->l, v);
        else if (v > n->val) n->r = add(n->r, v);
        return n;
    }

    bool find(Node* n, int v) const {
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

    void insert(int v) { root = add(root, v); }
    bool contains(int v) const { return find(root, v); }
    int size() const { return sz; }

    friend ostream& operator<<(ostream& os, const BST& t) {
        bool first = true;
        t.out(os, t.root, first);
        return os;
    }
};

int main() {
    int q, v;
    string cmd;
    cin >> q;
    BST t;

    while (q--) {
        cin >> cmd;
        if (cmd == "insert") { cin >> v; t.insert(v); }
        else if (cmd == "contains") { cin >> v; cout << (t.contains(v) ? "Yes\n" : "No\n"); }
        else if (cmd == "size") cout << t.size() << "\n";
        else if (cmd == "print") cout << t << "\n";
    }
}