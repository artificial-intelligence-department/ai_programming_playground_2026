#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    int key;
    Node *left = nullptr;
    Node *right = nullptr;
};

struct BST {
    Node *root = nullptr;
    int size = 0;
};
// пошук за правилом BST менші значення наліво, більші направо
bool findK(const BST &tree, int num) {
    Node *cur = tree.root;
    while(cur != nullptr) {
        if (num == cur->key) {
            return true;
        } 
        if (num < cur->key) {
            cur = cur->left;
        } else if (num > cur->key) {
            cur = cur->right;
        }
    }
    return false;
}

void insert(BST &tree, int num) {
    if (tree.root == nullptr) {
        Node *newN = new Node;
        newN->key = num;
        tree.root = newN;
        tree.size++;
        return;
    }
    Node *cur = tree.root;
    Node *prev = nullptr; // запам'ятовуємо попередника до якого причепимо новий вузол

    while (cur != nullptr) {
        if (num == cur->key) {
            return;
        }
        prev = cur;
        if (num < cur->key) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    Node *newN = new Node;
    newN->key = num;

    if (newN->key < prev->key) {
        prev->left = newN;
    } else {
        prev->right = newN;
    }
    tree.size++;
}
// симетричний обхід, ліве -> корінь -> праве (буде по зростанню)
void printNodes(ostream &os, Node *node) {
    if (node == nullptr) return;

    printNodes(os, node->left);

    os << node->key << " ";

    printNodes(os, node->right);
}

ostream& operator<<(ostream &os, const BST &tree) {
    printNodes(os, tree.root);

    return os;
}

void deleteN(Node *node) {
    if (node == nullptr) return;
    deleteN(node->left);
    deleteN(node->right);
    delete node;
}

void deleteTree(BST &tree) {
    deleteN(tree.root);
    tree.root = nullptr;
    tree.size = 0;
}


int main() {
    int Q;
    cin >> Q;

    BST tree;
    char text[10];

    for (int i = 0; i < Q; i++) {
        cin >> text;

        if (strcmp(text, "insert") == 0) {
            int num;
            cin >> num;
            insert(tree, num);
        } else if (strcmp(text, "contains") == 0) {
            int num;
            cin >> num;
            if (findK(tree, num)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        } else if (strcmp(text, "size") == 0) {
            cout << tree.size << endl;
        } else if (strcmp(text, "print") == 0) {
            cout << tree << endl;
        }
    }
    deleteTree(tree);
    return 0;
}