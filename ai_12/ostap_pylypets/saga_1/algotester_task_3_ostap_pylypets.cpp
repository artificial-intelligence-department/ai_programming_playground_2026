//халява

#include <iostream>
using namespace std;

int main(){
    const int maxValue = 100;

    int n = 0;
    cin >> n;

    // Умова 6: одновимірний масив — зберігає позначки про вже зустрінуті числа від 0 до maxValue
    bool seen[maxValue + 1] = {false};
    int count = 0;
    int x = 0;

    // Умова 10: for цикл — послідовно зчитує та обробляє n введених чисел
    for (int i = 0; i < n; i++){
        cin >> x;

        // Умова 11: оператори break і continue — continue пропускає значення поза межами [0..maxValue], break завершує цикл при досягненні максимуму унікальних чисел
        if (x < 0 || x > maxValue){
            continue;
        }

        // Умова 5: умовні оператори та розгалуження — перевіряє, чи число x ще не траплялося раніше
        if (!seen[x]){
            seen[x] = true;
            count++;
        }

        if (count == maxValue){
            break;
        }
    }

    cout << count << endl;

    return 0;
}