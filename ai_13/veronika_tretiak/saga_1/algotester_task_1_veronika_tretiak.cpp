#include <iostream>
using namespace std;

int main() {
    //Пункт №4 - використано цілочисельну константу для визначення розміру одновимірного масиву count
    const int MAX = 1000001;
    //Пункт №6 - використано одновимірний масив для перевірки, чи зустрічалось певне число раніше
    int count[MAX] = {};  
    int n, x;
    cin >> n;
    int operations = 0;
    for (int i = 0; i < n; i++) {
        cin >> x;

        if (x > 0 && count[x] == 0) {
            count[x] = 1;
            operations++;
        }
    }
cout << operations;
return 0;
}
