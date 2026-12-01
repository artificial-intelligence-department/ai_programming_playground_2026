/*Epic 6 - Фокус
Франчук Андрій
Ші - 14*/

#include <cstdio>

using namespace std;

struct Node {
    long long key;
    int cnt;    
    int size;   
    Node* left;
    Node* right;
};

Node* newNode(long long key) {
    Node* t = new Node;
    t->key = key;
    t->cnt = 1;
    t->size = 1;
    t->left = 0;
    t->right = 0;
    return t;
}

int sizeOf(Node* t) {
    return t ? t->size : 0;
}

void insertKey(Node*& root, long long key) {
    if (!root) {
        root = newNode(key);
        return;
    }
    Node* cur = root;
    while (true) {
        cur->size++;
        if (key == cur->key) {
            cur->cnt++;
            return;
        }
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
            res += sizeOf(t->left) + t->cnt;
            t = t->right;
        }
    }
    return res;
}

int countLessEq(Node* t, long long key) {
    int res = 0;
    while (t) {
        if (key < t->key) {
            t = t->left;
        } else {
            res += sizeOf(t->left) + t->cnt;
            t = t->right;
        }
    }
    return res;
}

int main() {
    char line[128];
    int n = 0;

    fgets(line, sizeof(line), stdin);
    sscanf(line, "%d", &n);

    Node* root = 0;

    for (int i = 0; i < n; i++) {
        fgets(line, sizeof(line), stdin);

        long long a, b;
        int k = sscanf(line, "%lld %lld", &a, &b);

        if (k == 1) {
            insertKey(root, a);
        } else if (k == 2) {
            int result = countLess(root, b) - countLessEq(root, a);
            if (result < 0) result = 0;
            printf("%d\n", result);
        }
    }

    return 0;
}