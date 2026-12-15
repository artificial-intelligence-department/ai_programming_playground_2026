#include <iostream>
using namespace std;

enum class Product
{
    WITHOUTG = 1,
    WITHOUTL = 2,
    VEGAN = 4,
    ORGAN = 8
};

struct product
{
    Product kind;
};

int main()
{
    int m;
    int f;
    if (!(cin >> m) || m < 0 || m > 15)
    {
        return 1;
    }
    if (!(cin >> f) || f < 0 || f > 15)
    {
        return 1;
    }

    int array[4];
    int temp = m;
    while (temp != 0)
    {
        for (int i = 0; i < 4; i++)
        {
            array[i] = temp % 2;
            temp /= 2;
        }
    }
    for (int i = 3; i >= 0; i--)
    {
        cout << array[i];
    }
    cout << endl;

    return 0;
}