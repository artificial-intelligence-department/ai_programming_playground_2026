#include <iostream>

using namespace std;

template <typename T>
class BinarySearchTree {
private:
    class Node {
    public:
        T value;
        Node* left;
        Node* right;

        Node(const T& v) : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int count;

    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    void printInOrder(ostream& out, Node* node, bool& first) const {
        if (node == nullptr) return;
        printInOrder(out, node->left, first);
        if (!first) out << ' ';
        out << node->value;
        first = false;
        printInOrder(out, node->right, first);
    }

public:
    BinarySearchTree() : root(nullptr), count(0) {}

    ~BinarySearchTree() {
        destroy(root);
    }

    void insert(const T& value) {
        Node** current = &root;
        while (*current != nullptr) {
            if (value < (*current)->value) {
                current = &(*current)->left;
            } else if ((*current)->value < value) {
                current = &(*current)->right;
            } else {
                return;
            }
        }
        *current = new Node(value);
        count++;
    }

    bool contains(const T& value) const {
        Node* current = root;
        while (current != nullptr) {
            if (value < current->value) {
                current = current->left;
            } else if (current->value < value) {
                current = current->right;
            } else {
                return true;
            }
        }
        return false;
    }

    int size() const {
        return count;
    }

    friend ostream& operator<<(ostream& out, const BinarySearchTree<T>& tree) {
        bool first = true;
        tree.printInOrder(out, tree.root, first);
        return out;
    }
};

bool equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return a[i] == b[i];
}

int main() {
    int q;
    cin >> q;

    BinarySearchTree<int> tree;
    char command[16];

    for (int i = 0; i < q; i++) {
        cin >> command;

        if (equals(command, "insert")) {
            int value;
            cin >> value;
            tree.insert(value);
        } else if (equals(command, "contains")) {
            int value;
            cin >> value;
            cout << (tree.contains(value) ? "Yes" : "No") << '\n';
        } else if (equals(command, "size")) {
            cout << tree.size() << '\n';
        } else if (equals(command, "print")) {
            cout << tree << '\n';
        }
    }

    return 0;
}
