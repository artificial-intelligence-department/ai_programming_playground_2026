#include <iostream>
using namespace std;

// 16. В коді використано свою структуру даних - для збереження залишку суми та лічильника купюр
struct Payment{
    int remaining;
    int billsCount = 0;
};

int main(){
    int n;
    cin >> n;

    Payment pay;
    pay.remaining = n;

    // 4. В коді використана як мінімум одна цілочисельна константа - задає кількість доступних номіналів купюр
    const int nominalsCount = 9;
    int nominals[nominalsCount] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    for(int i = 0; i < nominalsCount; i++){
        while(pay.remaining >= nominals[i]){
            pay.remaining -= nominals[i];
            pay.billsCount++;
        }
    }

    cout << pay.billsCount;
    return 0;
}