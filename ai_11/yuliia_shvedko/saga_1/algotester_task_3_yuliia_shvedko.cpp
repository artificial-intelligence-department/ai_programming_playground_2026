#include <iostream>
using namespace std;

struct Position
{
    int x, y, step;
};

Position a[1000000];
Position temp[1000000];

void mergeSort(int l, int r)
{
    if (r - l <= 1)
        return;

    int mid = (l + r) / 2;

    mergeSort(l, mid);
    mergeSort(mid, r);

    int i = l;
    int j = mid;
    int k = l;

    while (i < mid && j < r)
    {
        if (a[i].x < a[j].x ||
            (a[i].x == a[j].x && a[i].y < a[j].y) ||
            (a[i].x == a[j].x && a[i].y == a[j].y &&
             a[i].step < a[j].step))
        {
            temp[k] = a[i];
            i++;
        }
        else
        {
            temp[k] = a[j];
            j++;
        }

        k++;
    }

    while (i < mid)
    {
        temp[k] = a[i];
        i++;
        k++;
    }

    while (j < r)
    {
        temp[k] = a[j];
        j++;
        k++;
    }

    for (int i = l; i < r; i++)
        a[i] = temp[i];
}

int main()
{
    int x, y;
    cin >> x >> y;

    char s[1000000];
    cin >> s;

    int n = 0;

    while (s[n] != '\0')
        n++;

    a[0] = {x, y, 0};

    int i = 0;

    //використано do while цикл для кроку змійки
    do
    {
        if (s[i] == 'L')
            x--;
        else if (s[i] == 'R')
            x++;
        else if (s[i] == 'U')
            y++;
        else if (s[i] == 'D')
            y--;

        a[i + 1] = {x, y, i + 1};

        i++;

    } while (i < n);

    mergeSort(0, n + 1);

    int collision = 0;

    for (int i = 1; i <= n; i++)
    {
        if (a[i].x == a[i - 1].x &&
            a[i].y == a[i - 1].y)
        {
            if (collision == 0 || a[i].step < collision)
                collision = a[i].step;
        }
    }

    if (collision == 0)
        cout << "Success";
    else
    {
        cout << "Fail" << endl;
        cout << collision;
    }

    return 0;
}