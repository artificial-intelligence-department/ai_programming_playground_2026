#include <iostream>

// Рекурсія пошуку ще не готова до кінця

int find(int *boxes, int s, int e, int x, int &count)
{
    if (s >= e && boxes[s] < x)
        return 0;
    else if (s >= e)
        return s;
    int mid = (e - s) / 2;
    if (boxes[mid] > x)
        return find(boxes, mid + 1, e, x, count);
    else
        return find(boxes, s, mid, x, count);
}

int sum(int *boxes, int n, int i)
{
    if (i == n)
        return 0;
    return boxes[i] + sum(boxes, n, i + 1);
}

int main()
{
    int n, x, qnt, index = 0, count = 0;
    std::cin >> n >> x;

    int *boxes = new int[n];

    for (int i = 0; i < n; i++)
        std::cin >> boxes[i];

    index = find(boxes, 0, n - 1, x, count);
    qnt = sum(boxes, n, index);

    if (index)
    {
        std::cout << n - index << std::endl
                  << index + 1 << std::endl
                  << qnt << std::endl;
    }
    else
    {
        std::cout << 0 << std::endl
                  << 0 << std::endl
                  << 0 << std::endl;
    }

    delete[] boxes;

    return 0;
}