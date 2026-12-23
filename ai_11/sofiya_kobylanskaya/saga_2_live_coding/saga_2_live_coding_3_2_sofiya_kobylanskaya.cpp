#include <iostream>
using namespace std;

int findSum(int array[2000], int i, int n, int sum, int X)
{
    if (i == n)
    {
        return sum;
    }

    if (array[i] >= X)
    {
        sum += array[i];
    }
    return findSum(array, i + 1, n, sum, X);
}

int main()
{
    int n;
    int X;
    if (!(cin >> n) || n < 1 || n > 2000)
    {
        return 1;
    }
    if (!(cin >> X) || X < 1 || X > 1000)
    {
        return 1;
    }

    int array[2000];
    int count = 0;
    int index = -1;
    for (int i = 0; i < n; i++)
    {
        if (!(cin >> array[i]) || array[i] < 1 || array[i] > 1000)
        {
            return 1;
        }
        if (array[i] >= X)
        {
            count++;
        }
        if (index == -1 && array[i] == X)
        {
            index = i + 1;
        }
    }
    cout << count << endl;
    cout << index << endl;
    int Sum = findSum(array, 0, n, 0, X);
    cout << Sum << endl;

    return 0;
}