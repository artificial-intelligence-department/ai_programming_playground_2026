/*
    Лабораторна робота Алготестер. Завдання 78_2. Варіант 3.
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
struct TreeNode {
    T value;
    struct TreeNode<T> *left;
    struct TreeNode<T> *right;

    TreeNode(T v) {
        value = v;
        left = NULL;
        right = NULL;
    }
};

template <typename T>
struct Tree {
    struct TreeNode<T> *root = NULL;
    int count = 0;

    ~Tree() {
        clear(root);
    }

    int size() {
        return count;
    }

    void insert(T v) {
        root = insertNode(root, v);
    }

    bool contains(T v) {
        return containsNode(root, v);
    }

    struct TreeNode<T>* insertNode(struct TreeNode<T> *node, T v) {
        if (node == NULL) {
            count++;
            return new struct TreeNode<T>(v);
        }
        if (v < node->value) {
            node->left = insertNode(node->left, v);
        } else if (v > node->value) {
            node->right = insertNode(node->right, v);
        }
        return node;
    }

    bool containsNode(struct TreeNode<T> *node, T v) {
        if (node == NULL) {
            return false;
        }
        if (v == node->value) {
            return true;
        }
        if (v < node->value) {
            return containsNode(node->left, v);
        }
        return containsNode(node->right, v);
    }

    void printNode(ostream &os, struct TreeNode<T> *node, bool &first) {
        if (node == NULL) {
            return;
        }
        printNode(os, node->left, first);
        if (!first) {
            os << " ";
        }
        os << node->value;
        first = false;
        printNode(os, node->right, first);
    }

    void clear(struct TreeNode<T> *node) {
        if (node == NULL) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }
};

template <typename T>
ostream& operator<<(ostream &os, Tree<T> &t) {
    bool first = true;
    t.printNode(os, t.root, first);
    return os;
}

int main() {
    Tree<int> tree;

    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        char cmd[20];
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int v;
            cin >> v;
            tree.insert(v);
        } else if (strcmp(cmd, "contains") == 0) {
            int v;
            cin >> v;
            if (tree.contains(v)) {
                cout << "Yes" << "\n";
            } else {
                cout << "No" << "\n";
            }
        } else if (strcmp(cmd, "size") == 0) {
            cout << tree.size() << "\n";
        } else if (strcmp(cmd, "print") == 0) {
            cout << tree << "\n";
        }
    }
    return 0;
}