#include <iostream>

using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
};

struct BinarySearchTree {
    Node* root;
    int count;
};

Node* createNode(int value) {
    Node* node = new Node;
    node->value = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

void initTree(BinarySearchTree& tree) {
    tree.root = nullptr;
    tree.count = 0;
}

void insert(BinarySearchTree& tree, int value) {
    Node** current = &tree.root;
    while (*current != nullptr) {
        if (value < (*current)->value) {
            current = &(*current)->left;
        } else if (value > (*current)->value) {
            current = &(*current)->right;
        } else {
            return;
        }
    }
    *current = createNode(value);
    tree.count++;
}

bool contains(const BinarySearchTree& tree, int value) {
    Node* current = tree.root;
    while (current != nullptr) {
        if (value < current->value) {
            current = current->left;
        } else if (value > current->value) {
            current = current->right;
        } else {
            return true;
        }
    }
    return false;
}

int size(const BinarySearchTree& tree) {
    return tree.count;
}

void printInOrder(ostream& out, Node* node, bool& first) {
    if (node == nullptr) return;
    printInOrder(out, node->left, first);
    if (!first) out << ' ';
    out << node->value;
    first = false;
    printInOrder(out, node->right, first);
}

ostream& operator<<(ostream& out, const BinarySearchTree& tree) {
    bool first = true;
    printInOrder(out, tree.root, first);
    return out;
}

void destroy(Node* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return a[i] == b[i];
}

int main() {
    int q;
    cin >> q;

    BinarySearchTree tree;
    initTree(tree);
    char command[16];

    for (int i = 0; i < q; i++) {
        cin >> command;

        if (equals(command, "insert")) {
            int value;
            cin >> value;
            insert(tree, value);
        } else if (equals(command, "contains")) {
            int value;
            cin >> value;
            cout << (contains(tree, value) ? "Yes" : "No") << '\n';
        } else if (equals(command, "size")) {
            cout << size(tree) << '\n';
        } else if (equals(command, "print")) {
            cout << tree << '\n';
        }
    }

    destroy(tree.root);
    return 0;
}
