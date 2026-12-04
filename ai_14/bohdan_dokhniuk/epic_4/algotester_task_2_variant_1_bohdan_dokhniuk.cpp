/*
Algotester lab2
Дохнюк Богдан 
ШІ-14
Варіант 1
*/
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int a[100000];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    if (n == 1) {
        cout << 0;
        return 0;
    }

    int posMin = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < a[posMin]) {
            posMin = i;
        }
    }

    int posMax = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > a[posMax]) {
            posMax = i;
        }
    }

    int secondMin = 1000000;
    for (int i = 0; i < n; i++) {
        if (i != posMin && a[i] < secondMin) {
            secondMin = a[i];
        }
    }

    int secondMax = -1;
    for (int i = 0; i < n; i++) {
        if (i != posMax && a[i] > secondMax) {
            secondMax = a[i];
        }
    }

    int variant1 = a[posMax] - secondMin;  
    int variant2 = secondMax - a[posMin];  

    
    if (variant1 < variant2) {
        cout << variant1;
    } else {
        cout << variant2;
    }

    return 0;
}
