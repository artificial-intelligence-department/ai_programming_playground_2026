/*
Задача: Найбільша пара
Автор: Roman Lupiy
Група: ШІ-13
*/
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int numbers[200000];
    bool used[200000];
    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
        used[i] = false;
    }

    int bestSum = 0;

    // Кожен раунд: беремо найменше й найбільше число з тих, що лишилися
    for (int round = 0; round < n / 2; round++) {
        int minIndex = -1;
        int maxIndex = -1;

        for (int i = 0; i < n; i++) {
            if (used[i]) {
                continue;
            }
            if (minIndex == -1 || numbers[i] < numbers[minIndex]) {
                minIndex = i;
            }
            // >= потрібен, щоб при однакових числах мінімум і максимум
            // були різними елементами
            if (maxIndex == -1 || numbers[i] >= numbers[maxIndex]) {
                maxIndex = i;
            }
        }

        used[minIndex] = true;
        used[maxIndex] = true;

        int sum = numbers[minIndex] + numbers[maxIndex];
        if (round == 0 || sum > bestSum) {
            bestSum = sum;
        }
    }

    cout << bestSum << endl;
    return 0;
}