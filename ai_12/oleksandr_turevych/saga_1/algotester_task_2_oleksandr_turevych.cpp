#include <iostream>

using namespace std;

// 12. Рекурсивна функція використана для обчислення найбільшого спільного дільника (НСД) за алгоритмом Евкліда
long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int main() {
    int n;
    cin >> n;

    // 6. Одновимірний масив використаний для зберігання кількості голосів кожної партії
    long long votes[1000];
    for (int i = 0; i < n; i++) {
        cin >> votes[i];
    }

    long long commonGcd = votes[0];
    for (int i = 1; i < n; i++) {
        commonGcd = gcd(commonGcd, votes[i]);
    }

    long long totalSeats = 0;
    for (int i = 0; i < n; i++) {
        totalSeats += votes[i] / commonGcd;
    }

    cout << totalSeats << endl;

    return 0;
}
