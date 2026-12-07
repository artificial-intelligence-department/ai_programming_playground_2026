#include <iostream>
using namespace std;

int main(){
    //Вимога 6: використано одновимірний масив для зберігання номіналів купюр
    int value[9] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    int n;
    cin >> n;

    int count = 0;
    int i = 0;
    // Вимога 8: використано цикл do while для перебору номіналів купюр 
    do{
        //Вимога 11: використано оператори break та continue для виходу з циклу, коли всю суму розміняно і для пропуску купюр, номінал яких більший за залишок суми
        if(n == 0){
            break;
        }
        if(n < value[i]){
            i++;
            continue;
        }

        int quantity = n / value[i];
        count += quantity;
        n %= value[i];
        i++;
    }
    while(i < 9);

    cout << count;

    return 0;
}