/*
   Задача: Фокус (алготестер)
   Ільницька Софія
   Група ШІ-14
*/
#include <iostream>
#include <cstdio>
using namespace std;

// Вузол двійкового дерева пошуку
struct Node { int value; int count; Node *left; Node *right; };

// Рекурсивне додавання числа до дерева
void insert(Node *&root, int value) {
    // Якщо знайдено вільне місце, створюємо новий вузол
    if (root == NULL) {
        root = new Node;
        root->value = value;
        root->count = 1;
        root->left = NULL;
        root->right = NULL;
        return;
    }

    if (value < root->value) {
        insert(root->left, value);
    } else if (value > root->value) {
        insert(root->right, value);
    } else {
        root->count++;
    }
}

// Підрахунок чисел на відкритому проміжку (a; b)
int countRange(Node *root, int a, int b) {
    if (root == NULL) {
        return 0;
    }

    // Якщо число не перевищує ліву межу, перевіряємо лише праве піддерево
    if (root->value <= a) {
        return countRange(root->right, a, b);
    }

    // Якщо число не менше правої межі, перевіряємо лише ліве піддерево
    if (root->value >= b) {
        return countRange(root->left, a, b);
    }

    // Враховуємо повторення поточного числа та результати обох піддерев
    return root->count + countRange(root->left, a, b) + countRange(root->right, a, b);
}

// Рекурсивне звільнення пам'яті дерева
void freeTree(Node *root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int n;
    cin >> n;
    cin.ignore();  // Пропускаємо символ переходу на новий рядок

    Node *root = NULL;  // Початково дерево порожнє

    // Послідовна обробка всіх запитів
    for (int i = 0; i < n; i++) {
        char line[100];
        cin.getline(line, 100);

        int a, b;

        if (sscanf(line, "%d %d", &a, &b) == 2) {
            cout << countRange(root, a, b) << '\n';
        } else {
            insert(root, a);
        }
    }

    freeTree(root);

    return 0;
}