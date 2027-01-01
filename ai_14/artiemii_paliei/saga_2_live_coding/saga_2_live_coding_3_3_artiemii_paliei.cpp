#include <stdio.h>

void find(int *a, int n, int *&ptr_e, int *&ptr_h)
{
    ptr_e = a;
    ptr_h = a;
    for (int *i = a; i < a + n; i++)
    {
        if (*ptr_e > *i)
            ptr_e = i;
    }
    for (int *i = a; i < a + n; i++)
    {
        if (*ptr_h <= *i)
            ptr_h = i;
    }
}

void reverse(int *ptr1, int *ptr2)
{
    if (ptr1 > ptr2)
        while (ptr1 > ptr2)
        {
            int tmp = *ptr1;
            *ptr1 = *ptr2;
            *ptr2 = tmp;
            ptr1--;
            ptr2++;
        }
    else
        while (ptr1 < ptr2)
        {
            int tmp = *ptr1;
            *ptr1 = *ptr2;
            *ptr2 = tmp;
            ptr1++;
            ptr2--;
        }
}

int main()
{
    int n, count = 0;
    int *easiest, *heaviest;
    scanf("%i", &n);

    if (n < 1 || n > 1000)
    {
        printf("You entered invalid value\n");
        return 1;
    }

    int *a = new int[n];
    for (int *i = a; i < a + n; i++)
    {
        scanf("%i", i);
        if (*i < 1 || *i > 1000)
        {
            printf("You entered invalid value\n");
            delete[] a;
            return 1;
        }
    }

    find(a, n, easiest, heaviest);
    printf("%i %i\n", *easiest, int(easiest - a) + 1);
    printf("%i %i\n", *heaviest, int(heaviest - a) + 1);

    for (int *i = a; i < a + n; i++)
    {
        if (*i == *easiest)
            count++;
    }

    reverse(heaviest, easiest);

    printf("%i\n", count);

    for (int *i = a; i < a + n; i++)
        printf("%i ", *i);

    delete[] a;

    return 0;
}