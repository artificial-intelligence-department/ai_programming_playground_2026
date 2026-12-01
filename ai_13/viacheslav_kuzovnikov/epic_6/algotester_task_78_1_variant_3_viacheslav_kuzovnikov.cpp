/*
Lab 78_1
Кузовніков В'ячеслав
ШІ-13
Варіант 3
*/

#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

struct BST {
    Node* root;
    int tree_size;

    BST() : root(nullptr), tree_size(0) {}

    ~BST() {
        clear(root);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    Node* insertRec(Node* node, int val, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(val);
        }
        if (val < node->data) {
            node->left = insertRec(node->left, val, inserted);
        } else if (val > node->data) {
            node->right = insertRec(node->right, val, inserted);
        }
        return node;
    }

    void insert(int val) {
        bool inserted = false;
        root = insertRec(root, val, inserted);
        if (inserted) {
            tree_size++;
        }
    }

    bool contains(int val) const {
        Node* curr = root;
        while (curr != nullptr) {
            if (val == curr->data) return true;
            if (val < curr->data) curr = curr->left;
            else curr = curr->right;
        }
        return false;
    }

    int size() const {
        return tree_size;
    }

    void printInOrder(ostream& os, Node* node, bool& first) const {
        if (node == nullptr) return;
        printInOrder(os, node->left, first);
        if (!first) os << " ";
        os << node->data;
        first = false;
        printInOrder(os, node->right, first);
    }

    friend ostream& operator<<(ostream& os, const BST& tree) {
        bool first = true;
        tree.printInOrder(os, tree.root, first);
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) return 0;

    BST tree;
    char cmd[20];

    for (int i = 0; i < q; i++) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int val;
            cin >> val;
            tree.insert(val);
        } else if (strcmp(cmd, "contains") == 0) {
            int val;
            cin >> val;
            cout << (tree.contains(val) ? "Yes" : "No") << "\n";
        } else if (strcmp(cmd, "size") == 0) {
            cout << tree.size() << "\n";
        } else if (strcmp(cmd, "print") == 0) {
            cout << tree << "\n";
        }
    }

    return 0;
}