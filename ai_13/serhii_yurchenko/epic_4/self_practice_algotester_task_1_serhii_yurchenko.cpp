#include <iostream>

using namespace std;

int main() {
    const int maxSize = 100000;
    int size;
    if (!(cin >> size) || size < 1 || size > maxSize) return 0;

    int even[maxSize], odd[maxSize];
    int evenCount = 0, oddCount = 0;
    for (int i = 0; i < size; ++i) {
        int value;
        if (!(cin >> value)) return 1;
        if (value % 2 == 0) {
            even[evenCount++] = value;
        } else {
            odd[oddCount++] = value;
        }
    }

    if (evenCount > oddCount + 1 || oddCount > evenCount + 1) {
        cout << "-1\n";
        return 0;
    }

    bool takeEven = evenCount >= oddCount;
    int evenIndex = 0, oddIndex = 0;
    for (int i = 0; i < size; ++i) {
        if (i > 0) cout << ' ';
        if (takeEven) {
            cout << even[evenIndex++];
        } else {
            cout << odd[oddIndex++];
        }
        takeEven = !takeEven;
    }
    cout << '\n';
}
