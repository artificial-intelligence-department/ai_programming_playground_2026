#include<iostream>
using namespace std;
    
    // Вимога 12: використана рекурсивна функція для обчислення суми цифр
    int sumDigits(int n){
        if(n == 0){
            return 0;
        }
        return n % 10 + sumDigits(n / 10);
    }
    
    // Вимога 13: використано параметри та аргументи функції для передачі суми цифр на перевірку
    bool isLucky(int n){
        while(n > 0){
            int digit = n % 10;
            if(digit != 4 && digit != 7){
                return false;
            }
            n = n / 10;
        }
        return true;
    }

    int main(){
        int n;
        cin >> n;

        int count = 0;
        int i = 1;
        
        // Вимога 9: використано цикл while для перебору натуральних чисел від 1 до n
        while(i <= n){
            int sum = sumDigits(i);

            if(isLucky(sum)){
                count++;
            }
            i++;
        }
        cout << count;

    return 0;
}
