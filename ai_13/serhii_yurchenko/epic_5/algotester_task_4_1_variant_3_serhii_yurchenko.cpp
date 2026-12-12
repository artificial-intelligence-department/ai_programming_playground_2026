// Algotester Lab 4v3, реалізація зі STL. Сергій Юрченко, ШІ-13.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
bool comesBefore(long long a, long long b) {
    int groupA = a % 3; // Остача визначає групу.
    int groupB = b % 3;
    if (groupA != groupB) return groupA < groupB;
    if (groupA == 1) {
        return a > b;
    } else {
        return a < b;
    }
}

int main() {
    size_t n;
    if (!(cin >> n)) return 0;
    vector<long long> values(n);
    for (long long &value : values) cin >> value;
    // Після сортування дублікати стоять поруч.
    sort(values.begin(), values.end(), comesBefore);
    values.erase(unique(values.begin(), values.end()), values.end());

    cout << values.size() << '\n';
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << values[i];
    }
    cout << '\n';
}
