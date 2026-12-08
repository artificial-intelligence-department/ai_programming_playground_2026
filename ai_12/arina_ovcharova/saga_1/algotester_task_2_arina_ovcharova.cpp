#include <iostream>

using namespace std;

// Критерій: цілочисельна константа - кількість номіналів купюр незмінна
const int COUNT = 9;
const int NOTES[COUNT] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

int main() {
    long long n;
    cin >> n;

    long long total = 0;
    for (int i = 0; i < COUNT; i++) {
        total += n / NOTES[i];
        n %= NOTES[i];
    }
    cout << total << endl;
    return 0;
}
