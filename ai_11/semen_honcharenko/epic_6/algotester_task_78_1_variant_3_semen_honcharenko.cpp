/*
    Лабораторна робота Алготестер. Завдання 78_1. Варіант 3.
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
#include <cstring>
using namespace std;

struct TreeNode {
    int value;
    struct TreeNode *left;
    struct TreeNode *right;

    TreeNode(int v) {
        value = v;
        left = NULL;
        right = NULL;
    }
};

struct Tree {
    struct TreeNode *root = NULL;
    int count = 0;

    ~Tree() {
        clear(root);
    }

    int size() {
        return count;
    }

    void insert(int v) {
        root = insertNode(root, v);
    }

    bool contains(int v) {
        return containsNode(root, v);
    }

    struct TreeNode* insertNode(struct TreeNode *node, int v) {
        if (node == NULL) {
            count++;
            return new struct TreeNode(v);
        }
        if (v < node->value) {
            node->left = insertNode(node->left, v);
        } else if (v > node->value) {
            node->right = insertNode(node->right, v);
        }
        return node;
    }

    bool containsNode(struct TreeNode *node, int v) {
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

    void printNode(ostream &os, struct TreeNode *node, bool &first) {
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

    void clear(struct TreeNode *node) {
        if (node == NULL) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }
};

ostream& operator<<(ostream &os, Tree &t) {
    bool first = true;
    t.printNode(os, t.root, first);
    return os;
}

int main() {
    Tree tree;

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