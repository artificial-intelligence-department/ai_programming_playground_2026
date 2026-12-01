/*
    Задача: Алготестер. Лабораторна №78. Варіант 3. Рішення зі структурою
    Автор: Ільницька Софія
    Група: ШІ-14
*/
#include <iostream>
#include <cstring>
using namespace std;

// Структура одного вузла дерева
struct Node { int value; Node *left; Node *right; };
// Структура дерева
struct Tree { Node *root; int count; };

// Створення нового вузла
Node *createNode(int value) {
    Node *node = new Node;

    node->value = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

// Додавання елемента до дерева
void insert(Node *&node, int value, int &count) {
    // Знайшли вільне місце для нового вузла
    if (node == NULL) {
        node = createNode(value);
        count++;
        return;
    }

    // Менше значення додаємо ліворуч
    if (value < node->value) {
        insert(node->left, value, count);
    }

    // Більше значення додаємо праворуч
    else if (value > node->value) {
        insert(node->right, value, count);
    }
    // Якщо значення однакові, нічого не робимо
}

// Пошук елемента у дереві
bool contains(Node *node, int value) {
    if (node == NULL) {
        return false;
    }

    if (value == node->value) {
        return true;
    }

    if (value < node->value) {
        return contains(node->left, value);
    }

    return contains(node->right, value);
}

// Визначення розміру дерева
int size(const Tree &tree) {
    return tree.count;
}

// Виведення елементів у порядку зростання
void print(Node *node, ostream &out) {
    if (node == NULL) {
        return;
    }

    print(node->left, out);
    out << node->value << " ";
    print(node->right, out);
}

// Перевантаження оператора <<
ostream &operator<<(ostream &out, const Tree &tree) {
    print(tree.root, out);
    return out;
}

// Звільнення динамічної пам'яті
void freeTree(Node *node) {
    if (node == NULL) {
        return;
    }

    freeTree(node->left);
    freeTree(node->right);

    delete node;
}

int main() {
    Tree tree;
    tree.root = NULL;
    tree.count = 0;

    int Q;
    cin >> Q;

    char command[10];
    int value;

    for (int i = 0; i < Q; i++) {
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            cin >> value;
            insert(tree.root, value, tree.count);
        }

        else if (strcmp(command, "contains") == 0) {
            cin >> value;

            if (contains(tree.root, value)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        }

        else if (strcmp(command, "size") == 0) {
            cout << size(tree) << endl;
        }

        else if (strcmp(command, "print") == 0) {
            cout << tree << endl;
        }
    }

    freeTree(tree.root);
    return 0;
}