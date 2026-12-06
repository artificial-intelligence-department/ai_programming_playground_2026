#include <iostream>
using namespace std;

// 12. Рекурсивна функція для знаходження факторіалу
int factorial(int n, int m) // 13. Параметри та аргументи функції
{
    if(n == 0) return 1 % m;
    return n * factorial(n - 1, m) % m;
}

int main()
{
    int n, m;
    cin >> n >> m;

    int sum = 0;
    int i = 1;

    // 8. Цикл do while для обчислення суми факторіалів
    do
    {
        int f = factorial(i, m);

        if(f == 0) break; // 11. Оператор break для дострокового завершення циклу, коли усі наступні факторіали кратні m
        
        sum = (sum + f) % m;
        i++;
    }
    while(i <= n);

    cout << sum << endl;

    return 0;
}

