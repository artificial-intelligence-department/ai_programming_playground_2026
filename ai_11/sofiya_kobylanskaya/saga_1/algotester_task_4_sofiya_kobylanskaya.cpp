// Факторіал

#include <iostream>
using namespace std;

// Критерій 12: рекурсивна функція для підрахунку кількості нулів у кінці факторіала.
int countZeros(int n)
{
    if (n < 5)
    {
        return 0;
    }

    return n / 5 + countZeros(n / 5);
}

int main()
{
    int n;
    cin >> n;

    cout << countZeros(n) << endl;

    return 0;
}