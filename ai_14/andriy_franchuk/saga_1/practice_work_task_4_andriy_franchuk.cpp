#include <iostream>

using namespace std;

int main() {
    int N;
    cin >> N;

    // Критерій 7: в коді використана як мінімум одна дійсна змінна  - зберігає дробові числа одинарної точності
    float S = 0;
    float x;
    int i = 0;

    // Критерій 9: в коді використаний while цикл - використовується для введення N значень з консолі
    while(i < N){
        cin >> x;
        if(x > 0){
            S += x;
            i++;
        }
    }

    cout << S << endl;
    if(N > 0){
        cout << S/N << endl;
    }
    return 0;
}