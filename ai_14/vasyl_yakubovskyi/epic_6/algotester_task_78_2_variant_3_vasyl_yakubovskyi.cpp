/*
Task: lab 78_2v3
Name: Vasyl Yakubovskyi
Group: ШІ-14(II)
*/

#include <iostream>
#include <string>

using namespace std;

template <typename T>
class BST {
private:
    class Node {
    public:
        T key;
        Node* left;
        Node* right;

        Node(const T& val) {
            key = val;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int treeSize;

    void printInOrder(Node* node, ostream& out) const {
        if (node == nullptr) return;
        printInOrder(node->left, out);
        out << node->key << " ";
        printInOrder(node->right, out);
    }

    void clear(Node* node) {
        if (node == nullptr) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
        treeSize = 0;
    }

    ~BST() {
        clear(root);
    }

    void insert(const T& val) {
        if (root == nullptr) {
            root = new Node(val);
            treeSize++;
            return;
        }

        Node* curr = root;
        Node* parent = nullptr;

        while (curr != nullptr) {
            parent = curr;
            if (val < curr->key) {
                curr = curr->left;
            } else if (val > curr->key) {
                curr = curr->right;
            } else {
                return;
            }
        }

        if (val < parent->key) {
            parent->left = new Node(val);
        } else {
            parent->right = new Node(val);
        }
        treeSize++;
    }

    bool contains(const T& val) const {
        Node* curr = root;
        while (curr != nullptr) {
            if (val == curr->key) {
                return true;
            } else if (val < curr->key) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        return false;
    }

    int size() const {
        return treeSize;
    }

    friend ostream& operator<<(ostream& out, const BST<T>& tree) {
        tree.printInOrder(tree.root, out);
        return out;
    }
};

int main() {
    int Q;

    cin >> Q;

    BST<int> tree;
    string action;

    for (int i = 0; i < Q; i++) {
        cin >> action;
        if (action == "insert") {
            int val;
            cin >> val;
            tree.insert(val);
        } else if (action == "contains") {
            int val;
            cin >> val;
            if (tree.contains(val)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        } else if (action == "size") {
            cout << tree.size() << endl;
        } else if (action == "print") {
            cout << tree << endl;
        }
    }

    return 0;
}