#include <iostream>

using namespace std;

const int BILLS_COUNT = 9;

int main() {
    int n;
    cin >> n;

    int* bills = new int[BILLS_COUNT]{500, 200, 100, 50, 20, 10, 5, 2, 1};
    int totalBills = 0;
    int i = 0;

    // Критерій 8: do while цикл (гарантує перевірку хоча б одного номіналу купюр для розбиття суми)
    do {
        if (n < bills[i]) {
            i++;
            // Критерій 11: оператори break і continue (пропуск завеликих номіналів та достроковий вихід при залишку 0)
            continue;
        }
        while (n >= bills[i]) {
            n -= bills[i];
            totalBills++;
        }
        if (n == 0) {
            break;
        }
        i++;
    } while (i < BILLS_COUNT);
    cout << totalBills << endl;
    delete[] bills; 

    return 0;
}