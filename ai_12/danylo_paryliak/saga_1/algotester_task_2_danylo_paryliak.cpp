#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Company {
    int id;
    long long l;
    long long w;
};

// [Критерій 16] Своя структура даних: об'єднує ідентифікатор та параметри компанії.
bool cmp(Company a, Company b) {
    if (a.l * b.w != b.l * a.w) {
        return a.l * b.w < b.l * a.w;
    }
    return a.id < b.id;
}

int main() {
    int n;
    cin >> n;

    vector<Company> c(n);
    for (int i = 0; i < n; i++) {
        c[i].id = i + 1;
        cin >> c[i].l;
    }
    for (int i = 0; i < n; i++) {
        cin >> c[i].w;
    }

    sort(c.begin(), c.end(), cmp);

    for (int i = 0; i < n; i++) {
        cout << c[i].id << " ";
    }
    cout << '\n';

    return 0;
}