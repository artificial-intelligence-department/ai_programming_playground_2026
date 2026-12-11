// Algotester Lab 78v2 (шаблон класу)
#include <iostream>
#include <cstring>
using namespace std;

// шаблон класу - власний динамічний масив
template <typename T>
class DynArray
{
private:
    T *data;
    int count;    // скільки елементів зараз
    int capacity; // скільки місця зарезервовано

    // збільшуємо пам'ять у 2 рази, поки не вистачить місця
    void grow(int needSize)
    {
        int newCap = capacity;
        while (needSize >= newCap)
            newCap = newCap * 2;
        if (newCap == capacity)
            return;

        T *newData = new T[newCap];
        for (int i = 0; i < count; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCap;
    }

public:
    DynArray()
    {
        count = 0;
        capacity = 1;
        data = new T[capacity];
    }

    ~DynArray()
    {
        delete[] data;
    }

    DynArray(const DynArray &) = delete;
    DynArray &operator=(const DynArray &) = delete;

    int size() const { return count; }
    int getCapacity() const { return capacity; }

    void insert(int index, const T *arr, int k)
    {
        grow(count + k);
        for (int i = count - 1; i >= index; i--)
            data[i + k] = data[i];
        for (int i = 0; i < k; i++)
            data[index + i] = arr[i];
        count += k;
    }

    // видалення k елементів, починаючи з index
    void erase(int index, int k)
    {
        for (int i = index + k; i < count; i++)
            data[i - k] = data[i];
        count -= k;
    }

    // перегрузка []: читання і зміна елемента
    T &operator[](int index)
    {
        return data[index];
    }

    friend ostream &operator<<(ostream &os, const DynArray<T> &a)
    {
        for (int i = 0; i < a.count; i++)
        {
            if (i > 0)
                os << " ";
            os << a.data[i];
        }
        return os;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    DynArray<int> arr;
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
            arr.insert(index, tmp, n);
            delete[] tmp;
        }
        else if (strcmp(cmd, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            arr.erase(index, n);
        }
        else if (strcmp(cmd, "size") == 0)
        {
            cout << arr.size() << "\n";
        }
        else if (strcmp(cmd, "capacity") == 0)
        {
            cout << arr.getCapacity() << "\n";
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

    return 0;
}