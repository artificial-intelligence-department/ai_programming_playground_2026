/*Задача Баскетболіст (Algotester)(Контест)
Виконав: Сукач Андрій
Група: СШІ-14*/
#include <iostream>

using namespace std;

// 12. в коді використано рекурсивну функцію для підрахунку мінімальної кількості звернень до мага
// 13. в коді використано Параметри функції (n, m, k — змінні, які приймає функція для обчислень)
int countHrn(long long n, long long m, long long k);

int main(){
    long long n,m,k;
    cin >> n >> m >> k;

    if (n >= m){
        cout << 0;
        return 0;
    }

    if (m > n && k == 1){
        cout << -1;
        return 0;
    }

    cout << countHrn(n, m, k);// 13. в коді використано Аргументи функції (передаємо конкретні значення у функцію при виклику)

    return 0;
}

int countHrn(long long n, long long m, long long k){
    if (n < m){
    return (1 + countHrn(n * k, m, k));
    }
    return 0;
}