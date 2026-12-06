// Обробка масиву

#include <iostream>

bool elements[1000001]; // Вимога 6: Використання одновимірного масиву (Для збереження унікальних значень)

int main()
{
    long long n, a, count = 0, max = -1;
    std::cin >> n;
    for (int i = 0; i < n; i++)
    {
        std::cin >> a;
        elements[a] = true;
        if (a > max)
            max = a;
    }

    for (int i = 1; i <= max; i++)
        if (elements[i] == true)
            count++;

    std::cout << count;

    return 0;
}