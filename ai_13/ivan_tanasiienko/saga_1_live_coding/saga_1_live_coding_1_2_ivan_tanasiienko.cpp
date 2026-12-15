#include<iostream>

/*
Кількість способів підрахуйте рекурсивною функцією: для кожного 
товару є два варіанти, його беруть або не беруть. 
Найменшу кількість товарів знайдіть у цій самій рекурсії.
*/
// F -> 
// Робимо жадібний алгоритм, який поступово зменшує довжину ---
// Вираховуємо суму, після чого віднімаємо елементи по одному
// 2 6 7 9 12 \ 21 - сума = 36
// крок 1
// 2 6 7 9 - сума 24
// крок 2
/*
2 6 7 - сума 15

крок 3
2 6 7 12 - сума 27


*/

int findWays(int arr[], int len, int balance)
{
    static int ways = 0;
    if(len == 1) return ways;
    for(int i = len - 2; i >= 0; i--)
    {
        if(arr[i] + arr[len - 1] == balance) ways++;
    }
    return findWays(arr, len-1, balance);    
}

int main()
{
    int len, balance, bag[25];

    std::cin >> len >> balance;

    int ways = 0;

    for(int i = 0; i < len; i++) std::cin >> bag[i];

    for(int i = 0; i < len; i++)
    {
        for(int j = 0; j < len - 1; j++)
        {
            if(bag[j] > bag[j+1])
            {
                int temp = bag[j];
                bag[j] = bag[j+1];
                bag[j+1] = temp;
            }
        }
    }

    // for(int i = 0; i < len; i++) std::cout << bag[i] << " ";

    return 0;
}