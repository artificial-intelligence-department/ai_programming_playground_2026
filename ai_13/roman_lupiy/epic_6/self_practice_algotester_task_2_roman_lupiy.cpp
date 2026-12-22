#include <iostream>
using namespace std;

struct Range {
    int start;
    int end;
};

int main() {
    int n;
    if (!(cin >> n)) return 0;

    int* coords = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> coords[i];
    }

    int p;
    cin >> p;

    Range active = {p, p};
    int total = 0;

    for (int i = 0; i < n; i++) {
        int l = coords[i];
        int r = coords[i] + 1;

        if (r >= active.start && l <= active.end) {
            total++;
            if (l < active.start) active.start = l;
            if (r > active.end) active.end = r;
        }
    }

    cout << total << "\n";
    delete[] coords;
    return 0;
}