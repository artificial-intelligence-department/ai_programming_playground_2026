#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class BST {
public:
    struct Node {
        T value;
        Node *left = nullptr;
        Node *right = nullptr;
        Node(const T& val) : value(val) {}
    };
    int counter = 0;
    Node *root = nullptr;

       ~BST() {
        while (root != nullptr) {
            if (root->left != nullptr) {
                Node* leftChild = root->left;
                root->left = leftChild->right;
                leftChild->right = root;
                root = leftChild;
            } else {
                Node* next = root->right;
                delete root;
                root = next;
            }
        }
    }


    void insert(const T& value) {
        Node *p = root;
        if (root == nullptr) {
            counter++;
            root = new Node(value);
            return;
        }
        while (true) {
            if (p->value > value) {
                if (p->left == nullptr) {
                    p->left = new Node(value);
                    counter++;
                    return;
                } else {
                    p = p->left;
                }
            } else if (p->value < value) {
                if (p->right == nullptr) {
                    p->right = new Node(value);
                    counter++;
                    return;
                } else {
                    p = p->right;
                }
            } else if (p->value == value) {
                return;
            }
        }
    }

    bool contains(const T& value) const {
        Node *p = root;
        while (p != nullptr) {
            if (p->value < value) {
                p = p->right;
            } else if (p->value > value) {
                p = p->left;
            } else if (p->value == value) {
                return true;
            }
        }
        return false;
    }

    int size() const {
        return counter;
    }

    void printInOrder(ostream& os, Node* p) const {
        if (p == nullptr) return;
        printInOrder(os, p->left);
        os << p->value << " ";
        printInOrder(os, p->right);
    }

    friend ostream& operator<<(ostream& os, const BST<T>& tree) {
        tree.printInOrder(os, tree.root);
        return os;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    BST<int> tree;
    char cmd[20];
    cin >> Q;
    while (Q > 0) {
        cin >> cmd;
        if (strcmp(cmd, "insert") == 0) {
            int x;
            cin >> x;
            tree.insert(x);
        } else if (strcmp(cmd, "contains") == 0) {
            int x;
            cin >> x;
            cout << (tree.contains(x) ? "Yes\n" : "No\n");
        } else if (strcmp(cmd, "size") == 0) {
            cout << tree.size() << "\n";
        } else if (strcmp(cmd, "print") == 0) {
            cout << tree << "\n";
        }
        Q--;
    }
    return 0;
}
