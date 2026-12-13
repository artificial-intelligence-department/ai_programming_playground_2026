#include <iostream>

using namespace std;

int main() {
    long long n;
    cin >> n;

    if (n <= 0) {
        cout << "BAD";
        return 0;
    }

    long long temp = n;
    int count = 0;
    while (temp != 0) { //9.в коді використаний while цикл для підрахунку кількості цифр у числі
        temp /= 10;
        count++;
    }

    if (count < 2) {
        cout << "BAD";
        return 0;
    }

    int* arr = new int[count]; //6.в коді використаний одновимірний масив щоб записати число по цифрах
    
    for (int i = count - 1; i >= 0; i--) {
        arr[i] = n % 10;
        n /= 10;
    }

    bool valid_pr = false;
    if (arr[0] == 5 && (arr[1] >= 1 && arr[1] <= 5)) {
        valid_pr = true;
    }

    for (int i = count - 2; i >= 0; i -= 2) {
        arr[i] *= 2;
        if (arr[i] > 9) {
            arr[i] -= 9;
        }
    }

    long sum = 0;
    for (int i = 0; i < count; i++) {
        sum += arr[i];
    }

    if (sum % 10 == 0 && valid_pr) {
        cout << "VALID";
    } else {
        cout << "BAD";
    }

    delete[] arr;
    return 0;
}