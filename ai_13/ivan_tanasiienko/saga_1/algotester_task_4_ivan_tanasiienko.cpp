// Задача "Апельсини"

#include<iostream>

int main()
{
    // Критерій 1: використана цілочисельна змінна
    int a, b, c;

    std::cin >> a >> b >> c;

    if(a + b > c) std::cout << "YES" << std::endl;
    else std::cout << "NO" << std::endl;

    return 0;
}
