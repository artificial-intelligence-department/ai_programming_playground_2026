#include <iostream>
using namespace std;

const int max_columns = 100002;

struct Warehouse {
    bool lifted_column[max_columns] {};
    int lifted_count {0};

    void lift_platform(int p) {
        lifted_column[p] = true;
    }

    void add_battery(int left) {
        if (!lifted_column[left] && !lifted_column[left + 1]) return;
        lifted_column[left] = true;
        lifted_column[left + 1] = true;
        lifted_count++;
    }
};

int main() {
    int n;
    cin >> n;
    int *positions = new int[n];
    for (int i {0}; i < n; i++) cin >> positions[i];

    int p;
    cin >> p;

    Warehouse warehouse;
    warehouse.lift_platform(p);
    for (int i {0}; i < n; i++) warehouse.add_battery(positions[i]);

    cout << warehouse.lifted_count << endl;
    delete[] positions;
}