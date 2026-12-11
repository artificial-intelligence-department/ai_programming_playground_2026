#include <iostream>
using namespace std;

long long countZeros(long long n) { //13. в коді використано параметри та аргументи функції	-- для приймання поточного числа та подальшої перевірки подільності на 5
    if (n < 5) {
        return 0;
    }
    return (n / 5) + countZeros(n / 5); //12. в коді використано рекурсивну функцію  -- для послідовного ділення на 5 без використання циклів
}

int main (){
    long long n;
    cin >> n;

    cout << countZeros(n) << endl;
    return 0;
}