/*
Task: lab 78_1v3
Name: Vasyl Yakubovskyi
Group: ШІ-14(II)
*/

#include <iostream>
#include <string>

using namespace std;

struct Node {
    int key;
    Node* left = nullptr;
    Node* right = nullptr;
};

struct BST {
    Node* root = nullptr;
    int treeSize = 0;
};

void insert(BST& tree, int val) {
    if (tree.root == nullptr) {
        tree.root = new Node{val};
        tree.treeSize++;
        return;
    }

    Node* curr = tree.root;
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
        parent->left = new Node{val};
    } else {
        parent->right = new Node{val};
    }
    tree.treeSize++;
}

bool contains(const BST& tree, int val) {
    Node* curr = tree.root;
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

int size(const BST& tree) {
    return tree.treeSize;
}

void printInOrder(Node* node, ostream& out) {
    if (node == nullptr) return;
    printInOrder(node->left, out);
    out << node->key << " ";
    printInOrder(node->right, out);
}

ostream& operator<<(ostream& out, const BST& tree) {
    printInOrder(tree.root, out);
    return out;
}

void clear(Node* node) {
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

int main() {
    int Q;
    cin >> Q;

    BST tree;
    string action;

    for (int i = 0; i < Q; i++) {
        cin >> action;
        if (action == "insert") {
            int val;
            cin >> val;
            insert(tree, val);
        } else if (action == "contains") {
            int val;
            cin >> val;
            if (contains(tree, val)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        } else if (action == "size") {
            cout << size(tree) << endl;
        } else if (action == "print") {
            cout << tree << endl;
        }
    }

    clear(tree.root);
    return 0;
}