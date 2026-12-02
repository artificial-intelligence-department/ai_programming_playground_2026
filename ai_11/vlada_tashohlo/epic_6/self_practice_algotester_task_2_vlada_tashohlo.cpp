#include <iostream>
#include <cstring>

using namespace std;

// Дерево отрезков для суммы на отрезке и изменения одного элемента.
class SegmentTree {
public:
    SegmentTree(int size, const int* values);
    ~SegmentTree();

    void change(int index, int value);
    long long query(int left, int right) const;

private:
    int size;
    long long* tree;

    void build(int node, int left, int right, const int* values);
    void change(int node, int left, int right, int index, int value);
    long long query(int node, int left, int right,
                    int queryLeft, int queryRight) const;
};

int main() {
    int n, queryCount;
    cin >> n >> queryCount;

    int* values = new int[n];
    for (int i = 0; i < n; ++i)
        cin >> values[i];

    SegmentTree tree(n, values);
    delete[] values;

    for (int i = 0; i < queryCount; ++i) {
        char operation[10];
        cin >> operation;

        if (strcmp(operation, "query") == 0) {
            int left, right;
            cin >> left >> right;
            cout << tree.query(left - 1, right - 1) << '\n';
        } else if (strcmp(operation, "change") == 0) {
            int index, value;
            cin >> index >> value;
            tree.change(index - 1, value);
        }
    }

    return 0;
}

// Створює масив дерева та будує його за початковими значеннями.
SegmentTree::SegmentTree(int size, const int* values) : size(size) {
    tree = new long long[4 * size];
    build(1, 0, size - 1, values);
}

// Звільняє пам'ять, виділену для дерева.
SegmentTree::~SegmentTree() {
    delete[] tree;
}

// Рекурсивно будує вершини дерева.
void SegmentTree::build(int node, int left, int right, const int* values) {
    if (left == right) {
        tree[node] = values[left];
        return;
    }

    int middle = left + (right - left) / 2;
    build(node * 2, left, middle, values);
    build(node * 2 + 1, middle + 1, right, values);
    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

// Публічна операція заміни значення за індексом.
void SegmentTree::change(int index, int value) {
    change(1, 0, size - 1, index, value);
}

// Оновлює потрібний листок і перераховує суми на шляху до кореня.
void SegmentTree::change(int node, int left, int right, int index, int value) {
    if (left == right) {
        tree[node] = value;
        return;
    }

    int middle = left + (right - left) / 2;
    if (index <= middle)
        change(node * 2, left, middle, index, value);
    else
        change(node * 2 + 1, middle + 1, right, index, value);

    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

// Публічна операція запиту суми на відрізку.
long long SegmentTree::query(int left, int right) const {
    return query(1, 0, size - 1, left, right);
}

// Повертає суму для перетину поточного вузла із заданим відрізком.
long long SegmentTree::query(int node, int left, int right,
                             int queryLeft, int queryRight) const {
    if (queryLeft <= left && right <= queryRight)
        return tree[node];

    int middle = left + (right - left) / 2;
    long long result = 0;

    if (queryLeft <= middle)
        result += query(node * 2, left, middle, queryLeft, queryRight);
    if (queryRight > middle)
        result += query(node * 2 + 1, middle + 1, right,
                        queryLeft, queryRight);

    return result;
}
