#include <iostream>

using namespace std;

//13. В коді використано параметри та аргументи функції для передачі кількості студентів і команд у функцію розподілу
void printTeams(int n, int k) {
    if (n < k || n > 3 * k) {
        cout << "Impossible" << endl;
        return;
    }

    int remain = n - k;

    for (int i = 0; i < k; i++) {
        int teamSize = 1;

        if (remain >= 2) {
            teamSize += 2;
            remain -= 2;
        } else if (remain == 1) {
            teamSize += 1;
            remain -= 1;
        }

        cout << teamSize << " ";
    }
    cout << endl;
}

int main() {
    int n, k;
    cin >> n;
    cin >> k;

    printTeams(n, k);

    return 0;
}