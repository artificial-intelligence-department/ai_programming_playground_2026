//Задача "Депутатські гроші"

#include<iostream>

int main()
{
    // Критерій 4: використана цілочисельна константа
    const int nominalCount = 9;
    // Критерій 6: використаний одновимірний масив 
    const int nominals[nominalCount] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    int sum;
    std::cin >> sum;
    int banknotes = 0;
    int collected = 0;
    while (collected != sum)
    {
        for(int i = 0; i < nominalCount; i++)
        {
            if(nominals[i] <= sum - collected)
            {
                collected += nominals[i];
                banknotes++;
                break;
            }
        }
    }
    std::cout << banknotes << std::endl;
}
