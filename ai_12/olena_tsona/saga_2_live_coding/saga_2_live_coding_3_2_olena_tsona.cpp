#include <iostream>
using namespace std;

long long recursiveSum(int *arr, int n)
{
    if (n == 0)
        return 0;

    return *arr + recursiveSum(arr + 1, n - 1);
}

int main()
{
    int n;
    int X;
<<<<<<< HEAD:ai_12/olena_tsona/saga_2_live_coding_3_2_olena_tsona.cpp
    cin >> n >> X;                           // if(!cin || і перевірка діапазонів значень з умови) не встигла дописати тут валідацію такого типу
=======
    cin >> n >> X; // if(!cin || і перевірка діапазонів значень з умови) не встигла дописати тут валідацію
>>>>>>> 2f54a16e (move saga_2_live_coding_3_1 and 3_2 into saga_2_live_coding folder):ai_12/olena_tsona/saga_2_live_coding/saga_2_live_coding_3_2_olena_tsona.cpp
    int mas[n];

    for (int i = 0; i < n; i++)
    {
        cin >> mas[i];
    }

    int count = 0;
    long long sumX = 0;
    int sumIndex = -1;
    int firstX = -1;

    for (int i = 0; i < n; i++)
    {
<<<<<<< HEAD:ai_12/olena_tsona/saga_2_live_coding_3_2_olena_tsona.cpp
        if (mas[i] >= X)                      //не зробила рекурсивно поділом навпіл
        {                                        // реалізувала рекурсивно лиш пошук суми
=======
        if (mas[i] >= X) // не зробила рекурсивно поділом навпіл
        {                // реалізувала рекурсивно лиш пошук суми
>>>>>>> 2f54a16e (move saga_2_live_coding_3_1 and 3_2 into saga_2_live_coding folder):ai_12/olena_tsona/saga_2_live_coding/saga_2_live_coding_3_2_olena_tsona.cpp
            count++;
            if (mas[i] == X && mas[i - 1] > X)
            {
                firstX = i + 1;
            }
            if (mas[i] == X)
            {
                sumIndex = i;
            }
        }
    }

    int sumMas[sumIndex + 2];
    for (int i = 0; i < sumIndex + 1; i++)
    {
        sumMas[i] = mas[i];
    }

    if (firstX == -1)
    {
        firstX = 0;
    }
    sumX = recursiveSum(sumMas, sumIndex + 1);

    cout << count << endl;
    cout << firstX << endl;
    cout << sumX;
}
