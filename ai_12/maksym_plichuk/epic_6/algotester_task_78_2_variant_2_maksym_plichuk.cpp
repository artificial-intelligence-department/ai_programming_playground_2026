#include <iostream>
#include <string>
using namespace std;

template <typename T>
class DynamicArr
{
    T *data;
    int size;
    int capacity;

public:
    DynamicArr()
    {
        capacity = 1;
        size = 0;
        data = new T[capacity];
    }
    ~DynamicArr()
    {
        delete[] data;
        data = nullptr;
    }

    void resize()
    {
        int newCap = capacity * 2;

        T *newData = new T[newCap];
        for (int i = 0; i < capacity; i++)
        {
            newData[i] = data[i];
        }
        delete[] data;
        capacity = newCap;
        data = newData;
    }

    void insert(int id, int N, const T *params)
    {
       while (capacity <= size + N) {
            resize();
        }
        for (int i = size - 1; i >= id; i--) {
            data[i + N] = data[i];
        }
        for (int i = 0; i < N; i++) {
            data[id + i] = params[i];
        }
        size += N;
    }
    void erase(int id, int N)
    {
        if (size - N < 0)
        {
            return;
        }
        for (int i = id; i < size - N; i++)
        {
            data[i] = data[i + N];
        }
        size -= N;
    }
    void getSize()
    {
        cout << size << endl;
    }
    void getCapacity()
    {
        cout << capacity << endl;
    }

    T &operator[](int id)
    {
        return data[id];
    }

    void setById(int id, T val)
    {
        if (id > size - 1)
        {
            return;
        }
        data[id] = val;
    }
    
    friend ostream &operator<<(ostream &os, const DynamicArr<T> &arr)
    {
        for (int i = 0; i < arr.size; ++i)
        {
            os << arr.data[i] << " ";
        }
        return os;
    }
};

int main()
{

    int Q;
    cin >> Q;
    DynamicArr<int> arr;
    for (int i = 0; i < Q; i++)
    {
        string cmd;
        cin >> cmd;

        if (cmd == "insert")
        {
            int index, N;
            cin >> index >> N;
            int *params = new int[N];
            for (int j = 0; j < N; j++)
            {
                cin >> params[j];
            }
            arr.insert(index, N, params);
            delete[] params;
        }
        else if (cmd == "erase")
        {
            int index, N;
            cin >> index >> N;

            arr.erase(index, N);
        }
        else if (cmd == "size")
        {
            arr.getSize();
        }
        else if (cmd == "capacity")
        {
            arr.getCapacity();
        }
        else if (cmd == "get")
        {
            int index;
            cin >> index;
            cout << arr[index] << endl;
        }
        else if (cmd == "set")
        {
            int index, N;
            cin >> index >> N;

            arr[index] = N;
        }
        else if (cmd == "print")
        {
            cout << arr << endl;
        }
    }

    return 0;
}