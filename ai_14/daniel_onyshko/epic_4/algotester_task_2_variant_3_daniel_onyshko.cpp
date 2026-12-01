// Algotester Lab 2v3
// Онишко Даніель, ШІ-14

#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    long long* cells = new long long[n + 1];   // нумерація клітинок з 1
    for (int k = 1; k <= n; k++)
        cin >> cells[k];

    long long dron1 = 1, dron2 = n;             // dron1 - лівий, dron2 - правий
    const char* verdict;

    while (true) {
        // перевірка виконується і до першого зльоту
        if (dron1 == dron2)     { verdict = "Collision"; break; }
        if (dron1 > dron2)      { verdict = "Miss";      break; }
        if (dron1 + 1 == dron2) { verdict = "Stopped";   break; }

        // поки dron1 < dron2, обидва індекси лежать у межах [1, n]
        long long step1 = cells[dron1];
        long long step2 = cells[dron2];
        dron1 += step1;                      // лівий летить праворуч
        dron2 -= step2;                    
    }

    cout << dron1 << " " << dron2 << "\n" << verdict << "\n";

    delete[] cells;
    cells = nullptr;
    return 0;
}