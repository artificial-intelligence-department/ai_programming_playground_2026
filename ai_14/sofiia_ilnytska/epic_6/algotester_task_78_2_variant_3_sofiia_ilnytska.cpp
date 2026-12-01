/*
    Задача: Алготестер. Лабораторна №78. Варіант 3. Рішення з шаблоном класу
    Автор: Ільницька Софія
    Група: ШІ-14
*/
#include <iostream>
#include <cstring>
using namespace std;

// Шаблон класу двійкового дерева пошуку
template <typename T>
class Tree {
private:
    // Структура одного вузла
    struct Node { T value; Node *left; Node *right; };
    Node *root;
    int count;

    // Створення нового вузла
    Node *createNode(T value) {
        Node *node = new Node;

        node->value = value;
        node->left = NULL;
        node->right = NULL;

        return node;
    }

    // Рекурсивне додавання елемента
    void insertNode(Node *&node, T value) {
        if (node == NULL) {
            node = createNode(value);
            count++;
            return;
        }
        if (value < node->value) {
            insertNode(node->left, value);
        }
        else if (value > node->value) {
            insertNode(node->right, value);
        }
    }

    // Рекурсивний пошук елемента
    bool containsNode(Node *node, T value) const {
        if (node == NULL) {
            return false;
        }
        if (value == node->value) {
            return true;
        }
        if (value < node->value) {
            return containsNode(node->left, value);
        }

        return containsNode(node->right, value);
    }

    // Виведення елементів у порядку зростання
    void print(Node *node, ostream &out) const {
        if (node == NULL) {
            return;
        }

        print(node->left, out);
        out << node->value << " ";
        print(node->right, out);
    }

    // Звільнення пам'яті
    void freeTree(Node *node) {
        if (node == NULL) {
            return;
        }

        freeTree(node->left);
        freeTree(node->right);

        delete node;
    }

public:
    // Конструктор
    Tree() { root = NULL; count = 0; }

    // Додавання елемента
    void insert(T value) {
        insertNode(root, value);
    }

    // Пошук елемента
    bool contains(T value) const {
        return containsNode(root, value);
    }

    // Визначення розміру дерева
    int size() const {
        return count;
    }

    // Перевантаження оператора <<
    friend ostream &operator<<(ostream &out, const Tree &tree) {
        tree.print(tree.root, out);
        return out;
    }

    // Деструктор
    ~Tree() { freeTree(root); }
};

int main() {
    Tree<int> tree;

    int Q;
    cin >> Q;

    char command[10];
    int value;

    for (int i = 0; i < Q; i++) {
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            cin >> value;
            tree.insert(value);
        }

        else if (strcmp(command, "contains") == 0) {
            cin >> value;

            if (tree.contains(value)) {
                cout << "Yes" << endl;
            } else {
                cout << "No" << endl;
            }
        }

        else if (strcmp(command, "size") == 0) {
            cout << tree.size() << endl;
        }

        else if (strcmp(command, "print") == 0) {
            cout << tree << endl;
        }
    }

    return 0;
}