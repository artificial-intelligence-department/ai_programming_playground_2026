#include <iostream>
using namespace std;

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;

        Node(T v) {
            value = v;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    // Рекурсивне додавання
    void insert(Node*& node, T value) {
        if (node == nullptr) {
            node = new Node(value);
            return;
        }

        if (value < node->value) {
            insert(node->left, value);
        }
        else if (value > node->value) {
            insert(node->right, value);
        }
    }

    // Пошук елемента
    bool contains(Node* node, T value) const {
        if (node == nullptr) {
            return false;
        }

        if (node->value == value) {
            return true;
        }

        if (value < node->value) {
            return contains(node->left, value);
        }

        return contains(node->right, value);
    }

    // Підрахунок елементів
    int count(Node* node) const {
        if (node == nullptr) {
            return 0;
        }

        return 1 + count(node->left) + count(node->right);
    }

    // Виведення дерева
    void print(Node* node, ostream& out) const {
        if (node == nullptr) {
            return;
        }

        print(node->left, out);
        out << node->value << " ";
        print(node->right, out);
    }

    // Видалення вузлів
    void clear(Node* node) {
        if (node == nullptr) {
            return;
        }

        clear(node->left);
        clear(node->right);

        delete node;
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    void insert(T value) {
        insert(root, value);
    }

    bool contains(T value) const {
        return contains(root, value);
    }

    int size() const {
        return count(root);
    }

    void print(ostream& out) const {
        print(root, out);
    }

    ~BinarySearchTree() {
        clear(root);
    }
};

// Перевантаження оператора <<
template <typename T>
ostream& operator<<(ostream& out,
                    const BinarySearchTree<T>& tree) {
    tree.print(out);
    return out;
}

int main() {
    int Q;
    cin >> Q;

    BinarySearchTree<int> tree;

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