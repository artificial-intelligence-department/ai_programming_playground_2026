#include <iostream>

using namespace std;

struct Node {
    int key;
    Node *left;
    Node *right;

    Node(int val) {
        key = val;
        left = nullptr;
        right = nullptr;
    }
};

void clear(Node *n) {
    if (n == nullptr) return;
    clear(n->left);
    clear(n->right);
    delete n;
}

struct BST {
    Node* root = nullptr;
    int tree_size = 0; 

  
    void insertRec(Node*& node, int value) {
        if (node == nullptr) {
            node = new Node(value);
            tree_size++; 
            return;
        }
        if (value < node->key) {
            insertRec(node->left, value);
        } else if (value > node->key) {
            insertRec(node->right, value);
        }
    }

    void insert(int value) {
        insertRec(root, value); // І поле root метод теж бачить напряму
    }

    bool contains(int value) const {
    Node* curr = root;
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

    void printRec(Node *n, ostream& out) const {
        if (n == nullptr) {
            return;
        }
        printRec(n->left, out);
        out << n->key << " ";
        printRec(n->right, out); 
    }

    ~BST() {
        clear(root);
    }
};

ostream& operator<<(ostream& out, const BST& tree) {
    tree.printRec(tree.root, out);
    return out;
}

int main() {
    BST tree;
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
            if (tree.tree_size > 0) {
                cout << tree << "\n";
            }
        }
        else if (choice == "size") {
            cout << tree.size() << "\n";
        }
    }
}