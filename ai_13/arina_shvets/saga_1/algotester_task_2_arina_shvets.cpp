#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;

    int digits[10] = {};

    // Критерій 8: цикл do while для підрахунку цифр числа.
    do{
        digits[n % 10]++;
        n /= 10;
    } while (n > 0);

    int first = 1;

    while (digits[first] == 0){
        first++;
    }

    cout << first;
    digits[first]--;

    for (int i = 0; i < 10; i++){
        for (int j = 0; j < digits[i]; j++){
            cout << i;
        }
    }

    digits[first]++;

    cout << " ";

    for (int i = 9; i >= 0; i--){
        for (int j = 0; j < digits[i]; j++){
            cout << i;
        }
    }

    cout << endl;

    return 0;
}