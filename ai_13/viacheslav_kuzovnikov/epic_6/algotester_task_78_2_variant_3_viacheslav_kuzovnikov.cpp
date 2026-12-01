/*
Lab 78_2
Кузовніков В'ячеслав
ШІ-13
Варіант 3
*/

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class BST {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;

        Node(const T& val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int tree_size;

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    Node* insertRec(Node* node, const T& val, bool& inserted) {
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

    void printInOrder(ostream& os, Node* node, bool& first) const {
        if (node == nullptr) return;
        printInOrder(os, node->left, first);
        if (!first) os << " ";
        os << node->data;
        first = false;
        printInOrder(os, node->right, first);
    }

public:
    BST() : root(nullptr), tree_size(0) {}

    ~BST() {
        clear(root);
    }

    void insert(const T& val) {
        bool inserted = false;
        root = insertRec(root, val, inserted);
        if (inserted) {
            tree_size++;
        }
    }

    bool contains(const T& val) const {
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

    friend ostream& operator<<(ostream& os, const BST<T>& tree) {
        bool first = true;
        tree.printInOrder(os, tree.root, first);
        return os;
    }
};

int main() {
    int q;
    if (!(cin >> q)) return 0;

    BST<int> tree;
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