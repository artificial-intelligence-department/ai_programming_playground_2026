// 0004 - Офісна Вулиця. Частина 2

#include <iostream>
#include <algorithm>

using namespace std;

struct Company {
    long long len;
    long long workers;
    int id;
};

bool cmp(Company a, Company b) {
    return a.len * b.workers < b.len * a.workers;
}

int main() {
    int n;
    cin >> n;

    // Критерій 17: вказівник на динамічний масив структур для збереження даних про компанії
    Company* companies = new Company[n];

    for (int i = 0; i < n; i++) {
        cin >> companies[i].len;
        companies[i].id = i + 1;
    }

    for (int i = 0; i < n; i++) {
        cin >> companies[i].workers;
    }

    sort(companies, companies + n, cmp);

    for (int i = 0; i < n; i++) {
        if (i > 0) cout << " ";
        cout << companies[i].id;
    }
    cout << endl;

    delete[] companies;

    return 0;
}