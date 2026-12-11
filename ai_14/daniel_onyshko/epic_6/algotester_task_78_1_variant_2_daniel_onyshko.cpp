// AlgotesterLab 78v2 (тип int)
#include <iostream>
#include <cstring>
using namespace std;

// динамічний масив
struct IntArray
{
    int *data;    // вказівник на пам'ять
    int size;     // скільки елементів зараз
    int capacity; // скільки місця зарезервовано

    int &operator[](int index)
    {
        return data[index];
    }
};

void initArray(IntArray &a)
{
    a.size = 0;
    a.capacity = 1;
    a.data = new int[a.capacity];
}

void freeArray(IntArray &a)
{
    delete[] a.data;
    a.data = nullptr;
    a.size = 0;
    a.capacity = 0;
}

// якщо місця не вистачає - збільшуємо в 2 рази (фактор росту 2)
void growArray(IntArray &a, int needSize)
{
    int newCap = a.capacity;
    while (needSize >= newCap)
        newCap = newCap * 2;
    if (newCap == a.capacity)
        return;

    int *newData = new int[newCap];
    for (int i = 0; i < a.size; i++)
        newData[i] = a.data[i];
    delete[] a.data;
    a.data = newData;
    a.capacity = newCap;
}

void insertArray(IntArray &a, int index, const int *src, int k)
{
    growArray(a, a.size + k);
    for (int i = a.size - 1; i >= index; i--)
        a.data[i + k] = a.data[i];
    for (int i = 0; i < k; i++)
        a.data[index + i] = src[i];
    a.size += k;
}

// видалення k елементів, починаючи з index
void eraseArray(IntArray &a, int index, int k)
{
    for (int i = index + k; i < a.size; i++)
        a.data[i - k] = a.data[i];
    a.size -= k;
}

ostream &operator<<(ostream &os, const IntArray &a)
{
    for (int i = 0; i < a.size; i++)
    {
        if (i > 0)
            os << " ";
        os << a.data[i];
    }
    return os;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    IntArray arr;
    initArray(arr);

    int q;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        char cmd[16];
        cin >> cmd;

        if (strcmp(cmd, "insert") == 0)
        {
            int index, n;
            cin >> index >> n;
            int *tmp = new int[n];
            for (int j = 0; j < n; j++)
                cin >> tmp[j];
            insertArray(arr, index, tmp, n);
            delete[] tmp;
        }
        else if (strcmp(cmd, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            eraseArray(arr, index, n);
        }
        else if (strcmp(cmd, "size") == 0)
        {
            cout << arr.size << "\n";
        }
        else if (strcmp(cmd, "capacity") == 0)
        {
            cout << arr.capacity << "\n";
        }
        else if (strcmp(cmd, "get") == 0)
        {
            int index;
            cin >> index;
            cout << arr[index] << "\n";
        }
        else if (strcmp(cmd, "set") == 0)
        {
            int index, value;
            cin >> index >> value;
            arr[index] = value;
        }
        else if (strcmp(cmd, "print") == 0)
        {
            cout << arr << "\n";
        }
    }

    freeArray(arr);
    return 0;
}