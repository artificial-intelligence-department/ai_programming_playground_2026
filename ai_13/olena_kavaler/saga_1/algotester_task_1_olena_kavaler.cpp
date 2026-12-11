
#include <iostream>
using namespace std;

const int MAX_LEN = 10000;

int main() {
    int n;
    cin >> n;
    if (n < 1) {
        cout << "Некоректні вхідні дані" << endl;
        return 0;
    }
    // Вимога 17: вказівники на динамічні масиви, бо розмір n стає відомим тільки після введення
    int *lengths = new int[n];
    int *order = new int[n];
    int *countLen = new int[MAX_LEN + 1];
    int *startPos = new int[MAX_LEN + 1];
    for (int len = 0; len <= MAX_LEN; len++) {
        countLen[len] = 0;
    }
    // Вимога 6: одновимірний масив lengths зберігає довжини офісів усіх компаній
    bool correct = true;
    for (int i = 0; i < n; i++) {
        cin >> lengths[i];
        if (lengths[i] < 1 || lengths[i] > MAX_LEN) {
            correct = false;
        } else {
            countLen[lengths[i]]++;
        }
    }
    if (!correct) {
        cout << "Некоректні вхідні дані" << endl;
    } else {
        int pos = 0;
        for (int len = 1; len <= MAX_LEN; len++) {
            startPos[len] = pos;
            pos = pos + countLen[len];
        }
        for (int i = 0; i < n; i++) {
            order[startPos[lengths[i]]] = i + 1;
            startPos[lengths[i]]++;
        }
        for (int i = 0; i < n; i++) {
            cout << order[i] << " ";
        }
        cout << endl;
    }
    delete[] lengths;
    delete[] order;
    delete[] countLen;
    delete[] startPos;
    return 0;
}