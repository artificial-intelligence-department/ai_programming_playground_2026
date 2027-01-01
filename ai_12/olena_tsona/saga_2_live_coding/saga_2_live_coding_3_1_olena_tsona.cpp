#include <iostream>
using namespace std;

int sumOfDigits(long long a)
{
    int sum = 0;
    while (a != 0)
    {
        int digits = 0;
        digits = a % 16;

        sum = sum + digits;
        a = a / 16;
    }
    return sum;
}

int main()
{
    int w;
    int p;
    if (scanf("%d %d", &w, &p) != 2 || w < 1 || w > 65535 || p < 1 || p > 65535)
    {
        printf("Error");
        return 0;
    }
    long long price = 0;

    price = w * p / 1000;

    long long sum = 0;

    sum = (sumOfDigits(w) + sumOfDigits(p) + sumOfDigits(price)) % 16;

    printf("%0.4X %0.4X %0.6X\n", w, p, price);

    printf("%X\n", sum);

    int mark = w / 20000;

    switch (mark)
    {
    case 0:
        printf("BAG");
        break;
    case 1:
        printf("BOX");
        break;

    default:
        printf("CREATE");
        break;
    }
    return 0;
}