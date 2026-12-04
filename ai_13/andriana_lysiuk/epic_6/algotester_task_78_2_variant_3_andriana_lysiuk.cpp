/*
algotester lab 78
variant 3
шаблон класу
Лисюк Андріана
ШІ-13
*/

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T key;
        Node* left;
        Node* right;
        Node(const T& val) : key(val), left(nullptr), right(nullptr) {}
    };
   Node* root = nullptr;
    int count = 0;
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
public:
    BinarySearchTree() = default;
    ~BinarySearchTree() {
        destroy(root);
    }
    void insert(const T& val) {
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
    bool contains(const T& val) const {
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
    template <typename U>
    friend ostream& operator<<(ostream& os, const BinarySearchTree<U>& tree);
};
template <typename T>
ostream& operator<<(ostream& os, const BinarySearchTree<T>& tree) {
    bool first = true;
    tree.printInOrder(os, tree.root, first);
    return os;
}
int main() {
    int q;
    if (!(cin >> q)) return 0;
    BinarySearchTree<int> tree;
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