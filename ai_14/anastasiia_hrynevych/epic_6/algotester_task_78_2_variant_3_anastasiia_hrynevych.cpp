#include <iostream>

using namespace std;

template <typename T>

struct Node {
    T key;
    Node<T> *left;
    Node<T> *right;

    Node(T val) {
        key = val;
        left = nullptr;
        right = nullptr;
    }
};

template <typename T>

void clear(Node<T>* n) {
    if (n == nullptr) return;
    clear(n->left);
    clear(n->right);
    delete n;
}

template <typename T>

class BST {
private:
    Node<T>* root = nullptr;
    

    void clear(Node<T>* n) {
        if (n == nullptr) return;
        clear(n->left);
        clear(n->right);
        delete n;
    }

    void insertRec(Node<T>*& node, T value) {
        if (node == nullptr) {
            node = new Node<T>(value);
            tree_size++;
            return;
        }
        if (value < node->key) {
            insertRec(node->left, value);
        } else if (value > node->key) {
            insertRec(node->right, value);
        }
    }

    void printRec(Node<T>* n, ostream& out) const {
        if (n == nullptr) {
            return;
        }
        printRec(n->left, out);
        out << n->key << " ";
        printRec(n->right, out);
    }

        int tree_size = 0;

public:


    ~BST() {
        clear(root);
    }

    void insert(T value) {
        insertRec(root, value);
    }

    bool contains(T value) const {
        Node<T>* curr = root;
        while (curr != nullptr) {
            if (value == curr->key) {
                return true;
            }
            if (value < curr->key) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        return false;
    }

    int size() const {
        return tree_size;
    }

    friend ostream& operator<<(ostream& out, const BST<T>& tree) {
        tree.printRec(tree.root, out);
        return out;
    }
};

int main() {
    BST<int> tree;
    int Q;
    cin >> Q;

    while (Q--) {
        string choice;
        cin >> choice;

        if (choice == "insert") {
            int val;
            cin >> val;
            tree.insert(val);
        }
        else if (choice == "contains") {
            int val;
            cin >> val;
            bool res = tree.contains(val);
            if (res == true) cout << "Yes\n";
            else cout << "No\n";
        }
        else if (choice == "print") {
            if (tree.size() > 0) {
                cout << tree << "\n";
            }
        }
        else if (choice == "size") {
            cout << tree.size() << "\n";
        }
    }
}