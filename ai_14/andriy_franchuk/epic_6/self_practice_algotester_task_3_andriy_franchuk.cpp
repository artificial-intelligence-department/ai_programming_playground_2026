/*Epic 6 - Нормальні числа
Франчук Андрій
Ші - 14*/

#include <cstdio>

using namespace std;

struct Node {
    long long key;
    int size; 
    Node* left;
    Node* right;
};

Node* newNode(long long key) {
    Node* t = new Node;
    t->key = key;
    t->size = 1;
    t->left = 0;
    t->right = 0;
    return t;
}

int sizeOf(Node* t) {
    return t ? t->size : 0;
}

bool isPrime(long long x) {
    if (x < 2) return false;
    for (long long d = 2; d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

bool contains(Node* t, long long key) {
    while (t) {
        if (key == t->key) return true;
        if (key < t->key) t = t->left;
        else t = t->right;
    }
    return false;
}

void insertKey(Node*& root, long long key) {
    if (!root) {
        root = newNode(key);
        return;
    }
    Node* cur = root;
    while (true) {
        cur->size++;
        if (key < cur->key) {
            if (!cur->left) {
                cur->left = newNode(key);
                return;
            }
            cur = cur->left;
        } else {
            if (!cur->right) {
                cur->right = newNode(key);
                return;
            }
            cur = cur->right;
        }
    }
}

int countLess(Node* t, long long key) {
    int res = 0;
    while (t) {
        if (key <= t->key) {
            t = t->left;
        } else {
            res += sizeOf(t->left) + 1;
            t = t->right;
        }
    }
    return res;
}

int main() {
    int n;
    scanf("%d", &n);

    Node* root = 0;

    for (int i = 0; i < n; i++) {
        long long a;
        scanf("%lld", &a);

        printf("%d ", countLess(root, a));

        if (isPrime(a) && !contains(root, a)) {
            insertKey(root, a);
        }
    }
    printf("\n");

    return 0;
}