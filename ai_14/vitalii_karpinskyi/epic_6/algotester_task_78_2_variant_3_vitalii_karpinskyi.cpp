#include <iostream>
#include <cstring>

using namespace std;
// шаблон класу для любого типу даних Т
template <typename T>
class BST {
    private:
        class Node {
            public:
                T key;
                Node *left = nullptr;
                Node *right = nullptr;
        };

        Node *root = nullptr;
        int count = 0;
        // зворотний обхід, спочатку видаляємо нащадків а потім сам вузол
        void deleteN(Node *node) {
            if (node == nullptr) return;
            deleteN(node->left);
            deleteN(node->right);
            delete node;
        }

        void printNodes(ostream &os, Node *node) const {
            if (node == nullptr) return;

            printNodes(os, node->left);

            os << node->key << " ";

            printNodes(os, node->right);
}
    
    public:
        int size() const {
            return count;
        }

        bool findK(T num) const {
            Node *cur = root;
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

        void insert(T num) {
            if (root == nullptr) {
                Node *newN = new Node;
                newN->key = num;
                root = newN;
                count++;
                return;
            }
            Node *cur = root;
            Node *prev = nullptr;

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
            count++;
        }
        // friend дає оператору << доступ до приватних root та printNodes
        friend ostream& operator<<(ostream &os, const BST<T> &tree) {
            tree.printNodes(os, tree.root);
            return os;
        }
        // деструктор автоматично звільняє всю динамічну пам'ять в кінці роботи програми
        ~BST() {
            deleteN(root);
        }
};

int main() {
    int Q;
    cin >> Q;

    BST<int> tree;
    char text[10];

    for (int i = 0; i < Q; i++) {
        cin >> text;

        if (strcmp(text, "insert") == 0) {
            int num;
            cin >> num;
            tree.insert(num);
        } else if (strcmp(text, "contains") == 0) {
            int num;
            cin >> num;
            if (tree.findK(num)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        } else if (strcmp(text, "size") == 0) {
            cout << tree.size() << endl;
        } else if (strcmp(text, "print") == 0) {
            cout << tree << endl;
        }
    }
    return 0;
}