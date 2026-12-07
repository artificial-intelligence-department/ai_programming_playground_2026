#include <iostream>
using namespace std;

int main () {
    int n;
    cin >> n;
    //Критерій 6 - одновимірний масив зберігає введені числа.
    int numbers[100];

    int total = 0;
    int i = 0;

    //Критерій 9 - цикл while зчитує елементи та знаходить їхню суму.
    while (i < n) {
        cin >> numbers[i];
        total += numbers[i];
        i++;
    }
    int leftSum = 0;
    i = 0;

    while (i < n - 1) {
        leftSum += numbers[i];
        int rightSum = total - leftSum;
    
        if (leftSum == rightSum) {
            cout << "TAK\n";
            return 0;
        }
    
        i++;
    }
    cout << "NI\n";
    return 0;
}