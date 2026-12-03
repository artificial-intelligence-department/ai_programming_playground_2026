/*
Назва: Гори акумуляторів
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>

using namespace std;

const int MAXN = 100005;

struct Warehouse {
    int n;
    int p;
    int x[MAXN];
    bool lifted[MAXN];

    void read() {
        cin >> n;
        for (int i = 0; i < n; ++i) {
            cin >> x[i];
        }
        cin >> p;
    }

    int countLifted() {
        for (int i = 0; i < MAXN; ++i) {
            lifted[i] = false;
        }

        lifted[p] = true;

        int count = 0;

        for (int i = 0; i < n; ++i) {
            int leftCol = x[i];
            int rightCol = x[i] + 1;

            if (lifted[leftCol] || lifted[rightCol]) {
                count++;
                lifted[leftCol] = true;
                lifted[rightCol] = true;
            }
        }

        return count;
    }
};

int main() {
    
    Warehouse warehouse;
    warehouse.read();
    cout << warehouse.countLifted() << "\n";

    return 0;
}