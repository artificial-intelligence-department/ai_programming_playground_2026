/*
Saga 1. Програмний Код №8
Algotester, задача "Цікавий масив"
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
using namespace std;

int main () {

    int n;
    cin >> n;

    int a[100];
    for (int i = 0; i<n; i++) {
        cin >> a[i];
    }

    bool isFind = false;

    int k = 0;
    for (int i = 1; i<n; i++) {
        k = i;
        int sum1 = 0;
        int sum2 = 0;
        for (int j = 0; j<n; j++) {
            if (j < k) sum1 += a[j];
            else sum2 += a[j];
        }
        if (sum1 == sum2) {
            isFind = true;
            break;
        }
    }

    isFind ? cout << "TAK" : cout << "NI";

    return 0;
}