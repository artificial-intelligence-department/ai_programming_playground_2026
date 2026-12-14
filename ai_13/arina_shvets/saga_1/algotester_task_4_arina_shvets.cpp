#include <iostream>
using namespace std;

// Критерій 12: рекурсивна функція для перевірки цифр числа.
// Критерій 13: параметр n для передачі числа у функцію.
bool isLucky(int n){
    if (n == 0){
        return true;
    }

    int digit = n % 10;

    if (digit != 4 && digit != 7){
        return false;
    }

    return isLucky(n / 10);
}

int main(){
    int a;
    cin >> a;
    int x = a;

    if (x == 0){
        x = 1;
    }

    while (!isLucky(x)){
        x++;
    }

    cout << x - a << endl;

    return 0;
}