#include <algorithm>
#include <iostream>

using namespace std;

int main() {
    int numbers[4];
    for (int i = 0; i < 4; ++i) {
        cin >> numbers[i];
    }
    sort(numbers, numbers + 4);
    const int marichka = numbers[0] + numbers[3];
    const int zenyk = numbers[1] + numbers[2];
    if (marichka > zenyk) {
        cout << "Marichka\n";
    } else if (zenyk > marichka) {
        cout << "Zenyk\n";
    } else {
        cout << "Love always wins\n";
    }
    return 0;
}
