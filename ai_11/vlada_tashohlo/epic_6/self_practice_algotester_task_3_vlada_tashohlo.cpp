#include <iostream>

using namespace std;

// Дерево Фенвика, збережене у звичайному динамічному масиві.
class FenwickTree {
public:
    explicit FenwickTree(int size);
    ~FenwickTree();

    void add(int index, long long value);
    int longestPrefixAtMost(long long limit) const;

private:
    int size;
    long long* tree;
};

int main() {
    int n, queryCount;
    cin >> n >> queryCount;

    FenwickTree values(n);
    for (int i = 1; i <= n; ++i) {
        long long value;
        cin >> value;
        values.add(i, value);
    }

    for (int query = 0; query < queryCount; ++query) {
        int type;
        cin >> type;

        if (type == 1) {
            long long limit;
            cin >> limit;
            cout << values.longestPrefixAtMost(limit) << '\n';
        } else {
            int index;
            long long increase;
            cin >> index >> increase;
            values.add(index, increase);
        }
    }

    return 0;
}

// Створює дерево й вручну заповнює його нулями.
FenwickTree::FenwickTree(int size) : size(size) {
    tree = new long long[size + 1];
    for (int i = 0; i <= size; ++i)
        tree[i] = 0;
}

// Звільняє пам'ять, виділену для дерева.
FenwickTree::~FenwickTree() {
    delete[] tree;
}

// Додає value до елемента з індексом index.
void FenwickTree::add(int index, long long value) {
    for (int i = index; i <= size; i += i & -i)
        tree[i] += value;
}

// Повертає найбільшу довжину префікса із сумою не більшою за limit.
// У цій задачі всі числа додатні, тому сума префікса зростає.
int FenwickTree::longestPrefixAtMost(long long limit) const {
    int index = 0;
    long long prefixSum = 0;

    int step = 1;
    while (step <= size / 2)
        step *= 2;

    for (; step > 0; step /= 2) {
        int nextIndex = index + step;
        if (nextIndex <= size && prefixSum + tree[nextIndex] <= limit) {
            index = nextIndex;
            prefixSum += tree[nextIndex];
        }
    }

    return index;
}
