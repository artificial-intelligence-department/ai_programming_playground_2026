/*Algotester Task 78_1 Variant 3 
Автор: Сенько Вікторія
Група: ШІ-12 group3*/
#include <iostream>
#include <cstring>

using namespace std;
struct Node {
    Node *left=nullptr;
    Node *right=nullptr;
    int value;
};
struct Tree {
    Node *root=nullptr;
    int count=0;
};
void destroy(Node *n) {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}
void printNode(Node *n, ostream &out, bool &first) {
    if (n == nullptr) return;
    printNode(n->left, out, first);
    if (!first) out << " ";
    out << n->value;
    first=false;
    printNode(n->right, out, first);
}
void insert(Tree &t, int a) {
    if (t.root == nullptr) {
        t.root = new Node;
        t.root->value = a;
        t.count++;
        return;
    }
    Node *current = t.root;
    while (true) {
        if (a == current->value) {
            return;
        }
        if (a < current->value) {
            if (current->left == nullptr) {
                Node *elem = new Node;
                elem->value = a;
                current->left = elem;
                t.count++;
                return;
            }
            current = current->left;
        } else {
            if (current->right == nullptr) {
                Node *elem = new Node;
                elem->value = a;
                current->right = elem;
                t.count++;
                return;
            }
            current = current->right;
        }
    }
}
bool contains(const Tree &t, int a) {
    Node *current = t.root;
    while (current != nullptr) {
        if (a == current->value) {
            return true;
        }
        if (a < current->value) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return false;
}

int size(const Tree &t) {
    return t.count;
}
ostream& operator<<(ostream &out, const Tree &t) {
    bool first = true;
    printNode(t.root, out, first);
    return out;
}
int main() {
    int Q;
    cin >> Q;
    Tree t;
    for (int i=0; i<Q; i++) {
        char action[20];
        cin >> action;
        if (strcmp(action, "insert") == 0) {
            int v;
            cin >> v;
            insert(t, v);
        } else if (strcmp(action, "contains") == 0) {
            int v;
            cin >> v;
            if (contains(t, v)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        } else if (strcmp(action, "size") == 0) {
            cout << size(t) << endl;
        } else if (strcmp(action, "print") == 0) {
            cout << t << endl;
        }
    }
    destroy(t.root);
    return 0;
}