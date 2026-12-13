#include <iostream>
#include <string>
using namespace std;

int main(){
    int k;
    string s;

    cin >> k >> s;

    // 1. В коді використана як мінімум одна цілочисельна змінна - для підрахунку к-сті знайдених слів
    int count = 0;
    int l = s.length();

    for(int i = 0; i <= l - 6; i++){
        if(s[i] != 'T'){

            /* 11. В коді використано оператори break і continue - 
            continue пропускає символи, які не 'T'; break завершує цикл після знаходження k слів
            */
            continue;
        }

        if(s.substr(i, 6) == "TOILET"){
            count++;
            i += 5;

            if(count == k){
                break;
            }
        }
    }
    
    if(count >= k){
        cout << "YES";
    }else{
        cout << "NO";
    }
    return 0;
}