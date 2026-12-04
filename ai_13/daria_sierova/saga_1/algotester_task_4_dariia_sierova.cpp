#include <iostream>
using namespace std;

int main(){
    long long n;
    int k;
    cin >> n >> k;

    long long* p = new long long[k];

    for(int i = 0; i < k; i++){
        cin >> p[i];
    }

    int i = 0;
    //Вимога 9: використаний while цикл
    while(i < k){
        if(n == 1){
            break; ////Вимога 11.1: використано оператор break
        }

        if(n % p[i] != 0){
            i++;
            continue; //Вимога 11.2: використано оператор continue
        }

        //Вимога 8: використаний do while цикл
        do {
            n /= p[i];
        } while(n % p[i] == 0);

        i++;
    }

    if(n == 1){
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }

    delete[] p;

    return 0;
}