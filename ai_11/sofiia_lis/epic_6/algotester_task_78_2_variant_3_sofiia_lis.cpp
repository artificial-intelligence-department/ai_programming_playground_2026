/*
Епік 6. Algotester lab 78 task 2, variant 3
Авторка: Софія Ліс
Група: ші-11
*/

#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class BST {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;
    };

    Node* root = nullptr;
    int count = 0;

    void insertNode(Node*& node, T value) {
        if (node == nullptr) {
            node = new Node{value, nullptr, nullptr};
            count++;
            return;
        }

        if (value < node->value) {
            insertNode(node->left, value);
        } else if (value > node->value) {
            insertNode(node->right, value);
        }
        // однакові значення не додаю
    }

    void printNode(ostream& out, Node* node, bool& first) const {
        if (node == nullptr) {
            return;
        }

        printNode(out, node->left, first);

        if (!first) {
            out << ' ';
        }
        out << node->value;
        first = false;

        printNode(out, node->right, first);
    }

public:
    void insert(T value) {
        insertNode(root, value);
    }

    bool contains(T value) const {
        Node* cur = root;

        while (cur != nullptr) {
            if (value == cur->value) {
                return true;
            }

            if (value < cur->value) {
                cur = cur->left;
            } else {
                cur = cur->right;
            }
        }

        return false;
    }

    int size() const {
        return count;
    }

    friend ostream& operator<<(ostream& out, const BST& tree) {
        bool first = true;
        tree.printNode(out, tree.root, first);
        return out;
    }
};

int main() {
    BST<int> tree;

    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        char cmd[20];
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0) {
            int value;
            cin >> value;
            tree.insert(value);
        } else if (strcmp(cmd, "contains") == 0) {
            int value;
            cin >> value;

            if (tree.contains(value)) {
                cout << "Yes\n";
            } else {
                cout << "No\n";
            }
        } else if (strcmp(cmd, "size") == 0) {
            cout << tree.size() << '\n';
        } else if (strcmp(cmd, "print") == 0) {
            cout << tree << '\n';
        }
    }

    return 0;
}
