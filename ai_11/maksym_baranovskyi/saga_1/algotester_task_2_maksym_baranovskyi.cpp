#include <iostream>
using namespace std;

// вимога 12: рекурсивна функція. скільки ящиків треба, щоб набрати потрібну кількість підков.
// спочатку рахуємо для одного ящика, а потім скільки ще треба для решти
int boxes(int need, int k){
    if(need <= 0) return 0;
    return 1 + boxes(need - k, k);
}

int main(){
    int n, k, c; // вимога 1: цілочисельні змінні
    cin >> n >> k >> c;

    cout << boxes(4 * n, k) * c;
    return 0;
}
