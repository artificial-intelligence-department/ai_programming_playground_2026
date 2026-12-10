#include <iomanip>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int recursiveSum(const int* values, int count) {
    if (count == 0) {
        return 0;
    }
    return values[count - 1] + recursiveSum(values, count - 1);
}

int main() {
    const int COUNT = 10;
    int numbers[COUNT] = {};
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < COUNT; ++i) {
        numbers[i] = rand() % 10 + 1;
    }
    const int sum = recursiveSum(numbers, COUNT);
    const float average = static_cast<float>(sum) / COUNT;
    cout << "Numbers:";
    for (int i = 0; i < COUNT; ++i) {
        cout << ' ' << numbers[i];
    }
    cout << "\nSum = " << sum;
    cout << fixed << setprecision(2);
    cout << "\nAverage = " << average << '\n';
    return 0;
}
