/*
algotester lab 78
variant 3
звичайна структура для int
Лисюк Андріана
ШІ-13
*/

#include <iostream>
#include <cstring>

using namespace std;

struct BinarySearchTree {
    struct Node {
        int key;
        Node* left;
        Node* right;
        Node(int val) : key(val), left(nullptr), right(nullptr){}
    };
    Node* root = nullptr;
    int count = 0;
    void insert(int val) {
        if (root == nullptr) {
            root = new Node(val);
            count++;
            return;
        }
       Node* cur = root;
        while (true) {
            if (val == cur->key) {
                return;
            } else if (val < cur->key) {
                if (cur->left == nullptr) {
                    cur->left = new Node(val);
                    count++;
                    return;
                }
                cur = cur->left;
            } else {
                if (cur->right == nullptr) {
                    cur->right = new Node(val);
                    count++;
                    return;
                }
                cur = cur->right;
            }
        }
    }
    bool contains(int val) const {
        Node* cur = root;
        while (cur != nullptr) {
            if (val == cur->key) return true;
            cur = (val < cur->key) ? cur->left : cur->right;
        }
        return false;
    }
    int size() const {
        return count;
    }
    void printInOrder(ostream& os, Node* node, bool& first) const {
        if (node == nullptr) return;
        printInOrder(os, node->left, first);
        if (!first) os << " ";
        os << node->key;
        first = false;
        printInOrder(os, node->right, first);
    }
    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    ~BinarySearchTree() {
        destroy(root);
    }
};
ostream& operator<<(ostream& os, const BinarySearchTree& tree) {
    bool first = true;
    tree.printInOrder(os, tree.root, first);
    return os;
}
int main() {
    int q;
    if (!(cin >> q)) return 0;
    BinarySearchTree tree;
    char cmd[16];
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