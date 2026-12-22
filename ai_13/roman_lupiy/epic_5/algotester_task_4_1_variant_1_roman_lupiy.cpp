// Lab 4v1 - реалізація З використанням STL (vector + sort + <algorithm>)
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
using namespace std;

// Виводить множину: розмір, а в наступному рядку елементи за зростанням
void printSet(const vector<int> &s) {
    cout << s.size() << "\n";
    for (size_t i = 0; i < s.size(); ++i) {
        if (i) cout << " ";
        cout << s[i];
    }
    cout << "\n";
}

int main() {
    int n, m;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    cin >> m;
    vector<int> b(m);
    for (int &x : b) cin >> x;

    sort(a.begin(), a.end());          // алгоритми set_* працюють із посортованими діапазонами
    sort(b.begin(), b.end());

    vector<int> r;

    // 1. N - M
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(r));
    printSet(r); cout << "\n"; r.clear();

    // 2. M - N
    set_difference(b.begin(), b.end(), a.begin(), a.end(), back_inserter(r));
    printSet(r); cout << "\n"; r.clear();

    // 3. Перетин
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), back_inserter(r));
    printSet(r); cout << "\n"; r.clear();

    // 4. Об'єднання
    set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(r));
    printSet(r); cout << "\n"; r.clear();

    // 5. Симетрична різниця
    set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(r));
    printSet(r);

    return 0;
}
