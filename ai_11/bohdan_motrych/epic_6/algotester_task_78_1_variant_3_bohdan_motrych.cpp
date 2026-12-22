#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int v) {
        value = v;
        left = nullptr;
        right = nullptr;
    }
};

struct BinarySearchTree {
    Node* root;

    BinarySearchTree() {
        root = nullptr;
    }

    // Додавання елемента
    void insert(int value) {
        Node** current = &root;

        while (*current != nullptr) {
            if (value < (*current)->value) {
                current = &((*current)->left);
            }
            else if (value > (*current)->value) {
                current = &((*current)->right);
            }
            else {
                return; // Елемент вже існує
            }
        }

        *current = new Node(value);
    }

    // Перевірка наявності елемента
    bool contains(int value) const {
        Node* current = root;

        while (current != nullptr) {
            if (value == current->value) {
                return true;
            }

            if (value < current->value) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        return false;
    }

    // Кількість елементів
    int size() const {
        return count(root);
    }

    int count(Node* node) const {
        if (node == nullptr) {
            return 0;
        }

        return 1 + count(node->left) + count(node->right);
    }

    // Обхід дерева Inorder
    void print(Node* node, ostream& out) const {
        if (node == nullptr) {
            return;
        }

        print(node->left, out);
        out << node->value << " ";
        print(node->right, out);
    }

    // Очищення пам'яті
    void clear(Node* node) {
        if (node == nullptr) {
            return;
        }

        clear(node->left);
        clear(node->right);

        delete node;
    }

    ~BinarySearchTree() {
        clear(root);
    }
};

// Перевантаження оператора <<
ostream& operator<<(ostream& out,
                     const BinarySearchTree& tree) {
    tree.print(tree.root, out);
    return out;
}

int main() {
    int Q;
    cin >> Q;

    BinarySearchTree tree;

    while (Q--) {
        string command;
        cin >> command;

        if (command == "insert") {
            int value;
            cin >> value;

            tree.insert(value);
        }
        else if (command == "contains") {
            int value;
            cin >> value;

            cout << (tree.contains(value) ? "Yes" : "No")
                 << '\n';
        }
        else if (command == "size") {
            cout << tree.size() << '\n';
        }
        else if (command == "print") {
            cout << tree << '\n';
        }
    }

    return 0;
}